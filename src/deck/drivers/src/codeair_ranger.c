/*
 *    ||          ____  _ __
 * +------+      / __ )(_) /_______________ _____  ___
 * | 0xBC |     / __  / / __/ ___/ ___/ __ `/_  / / _ \
 * +------+    / /_/ / / /_/ /__/ /  / /_/ / / /_/  __/
 *  ||  ||    /_____/_/\__/\___/_/   \__,_/ /___/\___/
 *
 * Copyright 2021, Bitcraze AB
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Foobar is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Foobar.  If not, see <http://www.gnu.org/licenses/>.
 */
/* multiranger.c: Multiranger deck driver */
#include "deck.h"
#include "param.h"

#define DEBUG_MODULE "CAR"

#include "system.h"
#include "debug.h"
#include "log.h"
#include "pca95x4.h"
#include "vl53l1x.h"
#include "range.h"
#include "static_mem.h"

#include "i2cdev.h"

#include "FreeRTOS.h"
#include "task.h"

#include <stdlib.h>
#include <math.h>

static bool isInit = false;
static bool isTested = false;
static bool isPassed = false;
static uint16_t filterMask = 1 << VL53L1_RANGESTATUS_RANGE_VALID;

#define CAR_PIN_UP DECK_GPIO_IO1
#define CAR_PIN_FRONT DECK_GPIO_IO2
#define CAR_PIN_DOWN DECK_GPIO_IO4

NO_DMA_CCM_SAFE_ZERO_INIT static VL53L1_Dev_t devFront;
NO_DMA_CCM_SAFE_ZERO_INIT static VL53L1_Dev_t devUp;
NO_DMA_CCM_SAFE_ZERO_INIT static VL53L1_Dev_t devDown;

// Measurement noise model
static const float expPointA = 2.5f;
static const float expStdA = 0.0025f; // STD at elevation expPointA [m]
static const float expPointB = 4.0f;
static const float expStdB = 0.2f;    // STD at elevation expPointB [m]
static float expCoeff;

#define RANGE_OUTLIER_LIMIT 5000 // the measured range is in [mm]

static uint16_t range_last_z = 0;

static bool carInitSensor(VL53L1_Dev_t *pdev, deckPin_t shut_pin, char *name)
{
    bool status;

    // Bring up VL53 by releasing XSHUT
    digitalWrite(shut_pin, HIGH);
    // Let VL53 boot
    vTaskDelay(M2T(2));
    // Init VL53
    if (vl53l1xInit(pdev, I2C1_DEV))
    {
        DEBUG_PRINT("Init %s sensor [OK]\n", name);
        status = true;
    }
    else
    {
        DEBUG_PRINT("Init %s sensor [FAIL]\n", name);
        status = false;
    }

    return status;
}

static uint16_t carGetMeasurementAndRestart(VL53L1_Dev_t *dev)
{
    VL53L1_Error status = VL53L1_ERROR_NONE;
    VL53L1_RangingMeasurementData_t rangingData;
    uint8_t dataReady = 0;
    uint16_t range;

    while (dataReady == 0)
    {
        status = VL53L1_GetMeasurementDataReady(dev, &dataReady);
        vTaskDelay(M2T(1));
    }

    status = VL53L1_GetRangingMeasurementData(dev, &rangingData);
    range = rangingData.RangeMilliMeter;

    VL53L1_StopMeasurement(dev);
    status = VL53L1_StartMeasurement(dev);
    status = status;

    return range;
}

_Noreturn static void carTask(void *param)
{
    //VL53L1_Error status = VL53L1_ERROR_NONE;

    systemWaitStart();

    // Restart all sensors
    VL53L1_StopMeasurement(&devFront);
    VL53L1_StartMeasurement(&devFront);
    VL53L1_StopMeasurement(&devUp);
    VL53L1_StartMeasurement(&devUp);

    // From zranger2: down sensor is different than others, used for height estimation
    VL53L1_StopMeasurement(&devDown);
    VL53L1_StartMeasurement(&devDown);

    TickType_t lastWakeTime = xTaskGetTickCount();

    while (1)
    {
        vTaskDelayUntil(&lastWakeTime, M2T(100));
        rangeSet(rangeFront, carGetMeasurementAndRestart(&devFront) / 1000.0f);
        rangeSet(rangeUp, carGetMeasurementAndRestart(&devUp) / 1000.0f);
    }
}

_Noreturn static void carTaskZ(void *param) {
    TickType_t lastWakeTime;

    systemWaitStart();

    // Restart sensor
    VL53L1_StopMeasurement(&devDown);
    VL53L1_SetDistanceMode(&devDown, VL53L1_DISTANCEMODE_MEDIUM);
    VL53L1_SetMeasurementTimingBudgetMicroSeconds(&devDown, 25000);

    VL53L1_StartMeasurement(&devDown);

    lastWakeTime = xTaskGetTickCount();

    while (1) {
        vTaskDelayUntil(&lastWakeTime, M2T(25));

        range_last_z = carGetMeasurementAndRestart(&devDown);
        rangeSet(rangeDown, range_last_z / 1000.0f);

        // check if range is feasible and push into the estimator
        // the sensor should not be able to measure >5 [m], and outliers typically
        // occur as >8 [m] measurements
        if (range_last_z < RANGE_OUTLIER_LIMIT) {
            float distance = (float)range_last_z * 0.001f; // Scale from [mm] to [m]
            float stdDev = expStdA * (1.0f  + expf( expCoeff * (distance - expPointA)));
            rangeEnqueueDownRangeInEstimator(distance, stdDev, xTaskGetTickCount());
        }
    }
}

static void carInit()
{
    if (isInit)
    {
        return;
    }

    //all XSHUT lines low to prevent bus contention while setting up addresses
    pinMode(CAR_PIN_UP, OUTPUT);
    digitalWrite(CAR_PIN_UP, LOW);
    pinMode(CAR_PIN_DOWN, OUTPUT);
    digitalWrite(CAR_PIN_DOWN, LOW);
    pinMode(CAR_PIN_FRONT, OUTPUT);
    digitalWrite(CAR_PIN_FRONT, LOW);

    //create front/up sensor task
    xTaskCreate(carTask, CODEAIRRANGER_TASK_NAME, CODEAIRRANGER_TASK_STACKSIZE, NULL,
                CODEAIRRANGER_TASK_PRI, NULL);
    // create separate task for reading down ranger faster and at higher priority
    xTaskCreate(carTaskZ, ZRANGER2_TASK_NAME, ZRANGER2_TASK_STACKSIZE, NULL,
                ZRANGER2_TASK_PRI, NULL);

    // pre-compute constant in the measurement noise model for kalman, down ranger
    expCoeff = logf(expStdB / expStdA) / (expPointB - expPointA);

    isInit = true;
}

static bool carTest()
{
    if (isTested)
    {
        return isPassed;
    }

    isPassed = isInit;

    isPassed &= carInitSensor(&devFront, CAR_PIN_FRONT, "front");
    isPassed &= carInitSensor(&devUp, CAR_PIN_UP, "up");
    isPassed &= carInitSensor(&devDown, CAR_PIN_DOWN, "down");

    isTested = true;

    return isPassed;
}

static const DeckDriver codeairranger_deck = {
    .vid = 0xBC,
    .pid = 0x0C,
    .name = "airRanger",

    .usedGpio = 0,
    .usedPeriph = DECK_USING_I2C,

    .init = carInit,
    .test = carTest,
};

DECK_DRIVER(codeairranger_deck);

PARAM_GROUP_START(deck)

/**
 * @brief Nonzero if [Multi-ranger deck](%https://store.bitcraze.io/collections/decks/products/multi-ranger-deck) is attached
 */
PARAM_ADD_CORE(PARAM_UINT8 | PARAM_RONLY, bcMultiranger, &isInit)

PARAM_GROUP_STOP(deck)

PARAM_GROUP_START(codeairranger)
/**
 * @brief Filter mask determining which range measurements is to be let through based on the range status of the VL53L1 chip
 */
PARAM_ADD(PARAM_UINT16, filterMask, &filterMask)

PARAM_GROUP_STOP(codeairranger)
