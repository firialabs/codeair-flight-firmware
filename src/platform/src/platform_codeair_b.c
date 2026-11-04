/**
 *    ||          ____  _ __
 * +------+      / __ )(_) /_______________ _____  ___
 * | 0xBC |     / __  / / __/ ___/ ___/ __ `/_  / / _ \
 * +------+    / /_/ / / /_/ /__/ /  / /_/ / / /_/  __/
 *  ||  ||    /_____/_/\__/\___/_/   \__,_/ /___/\___/
 *
 * Crazyflie control firmware
 *
 * Copyright (C) 2011-2022 Bitcraze AB
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, in version 3.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 *
 * Platform functionality for the CF2 platform
 */

#define DEBUG_MODULE "PLATFORM"

#include <string.h>

#include "platform.h"
#include "exti.h"
#include "nvic.h"
#include "debug.h"
#include "motors.h"

// CodeAIR 1.0 M1 connector, front-left, PB8, TIM4_CH3
static const MotorPerifDef CODEAIR_MOTOR1 = BRUSHED_MOTOR_DEF(B, 8, 4, 3);

// CodeAIR 1.0 M2 connector, front-right, PB9, TIM4_CH4
static const MotorPerifDef CODEAIR_MOTOR2 = BRUSHED_MOTOR_DEF(B, 9, 4, 4);

// CodeAIR 1.0 M3 connector, back-left, PC6, TIM3_CH1
static const MotorPerifDef CODEAIR_MOTOR3 = BRUSHED_MOTOR_DEF(C, 6, 3, 1);

// CodeAIR 1.0 M4 connector, back-right, PA2, TIM2_CH3
static const MotorPerifDef CODEAIR_MOTOR4 = BRUSHED_MOTOR_DEF(A, 2, 2, 3);

const MotorPerifDef* motorMapCodeAIR[NBR_OF_MOTORS] =
        {
                &CODEAIR_MOTOR1,
                &CODEAIR_MOTOR2,
                &CODEAIR_MOTOR3,
                &CODEAIR_MOTOR4,
        };


static platformConfig_t configs[] = {
#ifdef CONFIG_SENSORS_CODEAIR
    {
            .deviceType = "CA11",
            .deviceTypeName = "CodeAIR 1.1.1",
            .sensorImplementation = SensorImplementation_CodeAIR,
            .physicalLayoutAntennasAreClose = false,
            .motorMap = motorMapCodeAIR,
        },
#endif
};

const platformConfig_t* platformGetListOfConfigurations(int* nrOfConfigs) {
  *nrOfConfigs = sizeof(configs) / sizeof(platformConfig_t);
  return configs;
}

void platformInitHardware() {
  //Low level init: Clock and Interrupt controller
  nvicInit();

  //EXTI interrupts
  extiInit();
}


// Config functions ------------------------

const char* platformConfigGetPlatformName() {
  return "CA11";
}
