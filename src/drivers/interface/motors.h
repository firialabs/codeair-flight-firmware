/**
 *    ||          ____  _ __
 * +------+      / __ )(_) /_______________ _____  ___
 * | 0xBC |     / __  / / __/ ___/ ___/ __ `/_  / / _ \
 * +------+    / /_/ / / /_/ /__/ /  / /_/ / / /_/  __/
 *  ||  ||    /_____/_/\__/\___/_/   \__,_/ /___/\___/
 *
 * Crazyflie control firmware
 *
 * Copyright (C) 2011-2012 Bitcraze AB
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
 * Motors.h - Motor driver header file
 *
 * The motors PWM ratio is a value on 16 bits (from 0 to 0xFFFF)
 * the functions of the driver will make the conversions to the actual PWM
 * precision (ie. if the precision is 8bits 0xFFFF and 0xFF00 are equivalents).
 *
 * The precision is set in number of bits by the define MOTORS_PWM_BITS
 * The timer prescaler is set by MOTORS_PWM_PRESCALE
 */
#ifndef __MOTORS_H__
#define __MOTORS_H__

#include <stdint.h>
#include <stdbool.h>
#include "config.h"
#include "autoconf.h"
/* ST includes */
#include "stm32fxxx.h"

/******** Defines ********/

// The following defines gives a PWM of 8 bits at ~328KHz for a sysclock of 168MHz
// CF2 PWM ripple is filtered better at 328kHz. At 168kHz the NCP702 regulator is affected.
#define TIM_CLOCK_HZ 84000000
#define MOTORS_PWM_BITS           8
#define MOTORS_PWM_PERIOD         ((1<<MOTORS_PWM_BITS) - 1)
#define MOTORS_PWM_PRESCALE       0
#define MOTORS_TIM_BEEP_CLK_FREQ  (84000000L / 5)
#define MOTORS_POLARITY           TIM_OCPolarity_High

// Abstraction of ST lib functions
#define MOTORS_GPIO_MODE          GPIO_Mode_AF
#define MOTORS_RCC_GPIO_CMD       RCC_AHB1PeriphClockCmd
#define MOTORS_RCC_TIM_CMD        RCC_APB1PeriphClockCmd
#define MOTORS_TIM_DBG_CFG        DBGMCU_APB2PeriphConfig
#define MOTORS_GPIO_AF_CFG(a,b,c) GPIO_PinAFConfig(a,b,c)

#ifdef CONFIG_MOTORS_ESC_PROTOCOL_ONESHOT125
/**
 * *WARNING* Make sure the brushless driver is configured correctly as on the Crazyflie with normal
 * brushed motors connected they can turn on at full speed when it is powered on!
 *
 * Generates a PWM wave at 2000 Hz update rate, with 125 - 250us high pulse, using the timer.
 */
  #define BLMC_PERIOD 0.0005   // 0.5ms = 2000Hz
  #define MOTORS_HIGH_PERIOD_ZERO  0.000125 // 125us for zero throttle

  #define MOTORS_BL_PWM_PRESCALE_RAW   (uint32_t)((TIM_CLOCK_HZ/0xFFFF) * BLMC_PERIOD + 1) // +1 is to not end up above 0xFFFF in the end
  #define MOTORS_BL_PWM_CNT_FOR_PERIOD (uint32_t)(TIM_CLOCK_HZ * BLMC_PERIOD / MOTORS_BL_PWM_PRESCALE_RAW)
  #define MOTORS_BL_PWM_CNT_FOR_HIGH   (uint32_t)(TIM_CLOCK_HZ * MOTORS_HIGH_PERIOD_ZERO / MOTORS_BL_PWM_PRESCALE_RAW)
  #define MOTORS_BL_PWM_PERIOD         MOTORS_BL_PWM_CNT_FOR_PERIOD
  #define MOTORS_BL_PWM_PRESCALE       (uint16_t)(MOTORS_BL_PWM_PRESCALE_RAW - 1)
  #define MOTORS_BL_POLARITY           TIM_OCPolarity_Low
#elif defined(CONFIG_MOTORS_ESC_PROTOCOL_ONESHOT42)
/**
 * *WARNING* Make sure the brushless driver is configured correctly as on the Crazyflie with normal
 * brushed motors connected they can turn on at full speed when it is powered on!
 *
 * Generates a PWM wave at 2000 Hz update rate, with 125 - 250us high pulse, using the timer.
 */
  #define BLMC_PERIOD 0.000085   // 85us = ~11700Hz
  #define MOTORS_HIGH_PERIOD_ZERO  0.000042 // 42us for zero throttle

  #define MOTORS_BL_PWM_PRESCALE_RAW   (uint32_t)((TIM_CLOCK_HZ/0xFFFF) * BLMC_PERIOD + 1) // +1 is to not end up above 0xFFFF in the end
  #define MOTORS_BL_PWM_CNT_FOR_PERIOD (uint32_t)(TIM_CLOCK_HZ * BLMC_PERIOD / MOTORS_BL_PWM_PRESCALE_RAW)
  #define MOTORS_BL_PWM_CNT_FOR_HIGH   (uint32_t)(TIM_CLOCK_HZ * MOTORS_HIGH_PERIOD_ZERO / MOTORS_BL_PWM_PRESCALE_RAW)
  #define MOTORS_BL_PWM_PERIOD         MOTORS_BL_PWM_CNT_FOR_PERIOD
  #define MOTORS_BL_PWM_PRESCALE       (uint16_t)(MOTORS_BL_PWM_PRESCALE_RAW - 1)
  #define MOTORS_BL_POLARITY           TIM_OCPolarity_Low
#elif defined(CONFIG_MOTORS_ESC_PROTOCOL_DSHOT)
/**
 * *WARNING* Make sure the brushless driver is configured correctly as on the Crazyflie with normal
 * brushed motors connected they can turn on at full speed when it is powered on!
 *
 */
#ifdef CONFIG_MOTORS_DSHOT_PWM_150KHZ
  #define MOTORS_BL_PWM_PERIOD         (TIM_CLOCK_HZ / 150000) // 150kHz bitrate DHSOT150
#endif
#ifdef CONFIG_MOTORS_DSHOT_PWM_300KHZ
  #define MOTORS_BL_PWM_PERIOD         (TIM_CLOCK_HZ / 300000) // 300kHz bitrate DHSOT300
#endif
#ifdef CONFIG_MOTORS_DSHOT_PWM_600KHZ
  #define MOTORS_BL_PWM_PERIOD         (TIM_CLOCK_HZ / 600000) // 600kHz bitrate DHSOT600
#endif
  #define MOTORS_BL_PWM_PRESCALE       (0)
  #define MOTORS_BL_POLARITY           TIM_OCPolarity_Low
  #define MOTORS_TIM_VALUE_FOR_0       (uint16_t)(MOTORS_BL_PWM_PERIOD * 0.37425)
  #define MOTORS_TIM_VALUE_FOR_1       (uint16_t)(MOTORS_BL_PWM_PERIOD * 0.7485)
  #define DSHOT_FRAME_SIZE             16
  #define DSHOT_DMA_BUFFER_SIZE        17 /* With zero ending  */
  #define DSHOT_MIN_THROTTLE           48
  #define DSHOT_MAX_THROTTLE           2047
  #define DSHOT_RANGE                  (DSHOT_MAX_THROTTLE - DSHOT_MIN_THROTTLE)

  #define MOTORS_BL_PWM_CNT_FOR_HIGH   1
#else
/**
 * *WARNING* Make sure the brushless driver is configured correctly as on the Crazyflie with normal
 * brushed motors connected they can turn on at full speed when it is powered on!
 *
 * Generates a PWM wave (50 - 400 Hz update rate with 1-2 ms high pulse) using the timer. That way we can use the same
 * base as for the regular PWM driver. This means it will be a PWM with a period of the update rate configured to be high
 * only in the 1-2 ms range.
 */
  #define BLMC_PERIOD 0.0025   // 2.5ms = 400Hz
  #define MOTORS_HIGH_PERIOD_ZERO  0.001 // 1ms for zero throttle

  #define MOTORS_BL_PWM_PRESCALE_RAW   (uint32_t)((TIM_CLOCK_HZ/0xFFFF) * BLMC_PERIOD + 1) // +1 is to not end up above 0xFFFF in the end
  #define MOTORS_BL_PWM_CNT_FOR_PERIOD (uint32_t)(TIM_CLOCK_HZ * BLMC_PERIOD / MOTORS_BL_PWM_PRESCALE_RAW)
  #define MOTORS_BL_PWM_CNT_FOR_HIGH   (uint32_t)(TIM_CLOCK_HZ * MOTORS_HIGH_PERIOD_ZERO / MOTORS_BL_PWM_PRESCALE_RAW)
  #define MOTORS_BL_PWM_PERIOD         MOTORS_BL_PWM_CNT_FOR_PERIOD
  #define MOTORS_BL_PWM_PRESCALE       (uint16_t)(MOTORS_BL_PWM_PRESCALE_RAW - 1)
  #define MOTORS_BL_POLARITY           TIM_OCPolarity_Low
#endif

#define NBR_OF_MOTORS 4
// Motors IDs define
// todo: this appears to be the only location that determines physical location of motors
// firia remapped for our numbering scheme:
#define MOTOR_M1  1 // cf's front-right, CodeAIR M2
#define MOTOR_M2  3 // cf's back-right, CodeAIR M4
#define MOTOR_M3  2 // cf's back-left, CodeAIR M3
#define MOTOR_M4  0 // cf's front-left, CodeAIR M1

// Test defines
#define MOTORS_TEST_RATIO         (uint16_t)(0.2*(1<<16))
#define MOTORS_TEST_ON_TIME_MS    50
#define MOTORS_TEST_DELAY_TIME_MS 50

// Sound defines
#define A3 220.00f
#define AS3 233.08f
#define BF3 (AS3)
#define B3 246.94f
#define C4 261.63f
#define CS4 277.18f
#define DF4 (CS4)
#define D4 293.66f
#define DS4 311.13f
#define EF4 (DS4)
#define E4 329.63f
#define F4 349.23f
#define FS4 369.99f
#define GF4 (FS4)
#define G4 392.00f
#define GS4 415.30f
#define AF4 (GS4)
#define A4 440.00f
#define AS4 466.16f
#define BF4 (AS4)
#define B4 493.88f
#define C5 523.25f
#define CS5 554.37f
#define DF5 (CS5)
#define D5 587.33f
#define DS5 622.25f
#define EF5 (DS5)
#define E5 659.26f
#define F5 698.46f
#define FS5 739.99f
#define GF5 (FS5)
#define G5 783.99f
#define GS5 830.61f
#define AF5 (GS5)
#define A5 880.00f
#define AS5 932.33f
#define BF5 (AS5)
#define B5 987.77f
#define C6 1046.50f
#define CS6 1108.73f
#define DF6 (CS6)
#define D6 1174.66f
#define DS6 1244.51f
#define EF6 (DS6)
#define E6 1318.51f
#define F6 1396.91f
#define FS6 1479.98f
#define GF6 (FS6)
#define G6 1567.98f
#define GS6 1661.22f
#define AF6 (GS6)
#define A6 1760.00f
#define AS6 1864.66f
#define BF6 (AS6)
#define B6 1975.53f
#define C7 2093.00f
#define CS7 2217.46f
#define DF7 (CS7)
#define D7 2349.32f
#define DS7 2489.02f
#define EF7 (DS7)
#define E7 2637.02f
#define F7 2793.83f
#define FS7 2959.96f
#define GF7 (FS7)
#define G7 3135.96f
#define GS7 3322.44f
#define AF7 (GS7)
#define A7 3520.00f
#define AS7 3729.31f
#define BF7 (AS7)
#define B7 3951.07f
// Sound duration defines
#define EIGHTS 125
#define QUAD 250
#define HALF 500
#define FULL 1000
#define STOP 0

typedef enum
{
  BRUSHED,
  BRUSHLESS,
} motorsDrvType;

typedef struct
{
  motorsDrvType drvType;
  uint32_t      gpioPerif;
  GPIO_TypeDef* gpioPort;
  uint16_t      gpioPin;
  uint16_t      gpioPinSource;
  uint32_t      gpioOType;
  uint8_t       gpioAF;
  uint32_t      gpioPowerswitchPerif;
  GPIO_TypeDef* gpioPowerswitchPort;
  uint16_t      gpioPowerswitchPin;
  uint32_t      timPerif;
  TIM_TypeDef*  tim;
  uint16_t      timPolarity;
  uint32_t      timDbgStop;
  uint32_t      timPeriod;
  uint16_t      timPrescaler;
  DMA_Stream_TypeDef *DMA_stream;
  uint32_t      DMA_Channel;
  uint32_t      DMA_PerifAddr;
  uint16_t      TIM_DMASource;
  uint8_t       DMA_IRQChannel;
  /* Function pointers */
  void (*setCompare)(TIM_TypeDef* TIMx, uint32_t Compare);
  uint32_t (*getCompare)(TIM_TypeDef* TIMx);
  void (*ocInit)(TIM_TypeDef* TIMx, TIM_OCInitTypeDef* TIM_OCInitStruct);
  void (*preloadConfig)(TIM_TypeDef* TIMx, uint16_t TIM_OCPreload);
} MotorPerifDef;

/**
 * @brief Macro to define a MotorPerifDef for a brushed motor using
 *        default PWM period and prescaler, push-pull, high polarity. (Firia Labs)
 *
 * @param port GPIO port letter
 * @param pin GPIO pin number
 * @param timer Timer number
 * @param channel Timer channel number
 */
#define BRUSHED_MOTOR_DEF(port, pin, timer, channel) \
    { \
        .drvType       = BRUSHED, \
        .gpioPerif     = RCC_AHB1Periph_GPIO##port, \
        .gpioPort      = GPIO##port, \
        .gpioPin       = GPIO_Pin_##pin, \
        .gpioPinSource = GPIO_PinSource##pin, \
        .gpioOType     = GPIO_OType_PP, \
        .gpioAF        = GPIO_AF_TIM##timer, \
        .timPerif      = RCC_APB1Periph_TIM##timer, \
        .tim           = TIM##timer, \
        .timPolarity   = TIM_OCPolarity_High, \
        .timDbgStop    = DBGMCU_TIM##timer##_STOP, \
        .timPeriod     = MOTORS_PWM_PERIOD, \
        .timPrescaler  = MOTORS_PWM_PRESCALE, \
        .setCompare    = TIM_SetCompare##channel, \
        .getCompare    = TIM_GetCapture##channel, \
        .ocInit        = TIM_OC##channel##Init, \
        .preloadConfig = TIM_OC##channel##PreloadConfig, \
    }

typedef struct {
  uint16_t onPeriodMsec;
  uint16_t offPeriodMsec;
  uint16_t varianceMeasurementStartMsec;
  uint16_t onPeriodPWMRatioProp;
  uint16_t onPeriodPWMRatioBat;
} MotorHealthTestDef;

/**
 * Motor mapping configurations
 */
extern const MotorPerifDef* motorMapNoMotors[NBR_OF_MOTORS];
extern const MotorPerifDef* motorMapDefaultBrushed[NBR_OF_MOTORS];
extern const MotorPerifDef* motorMapDefaltConBrushless[NBR_OF_MOTORS];
extern const MotorPerifDef* motorMapBigQuadDeck[NBR_OF_MOTORS];
extern const MotorPerifDef* motorMapBoltBrushless[NBR_OF_MOTORS];
extern const MotorPerifDef* motorMapBolt11Brushless[NBR_OF_MOTORS];
extern const MotorPerifDef* motorMapBolt11Brushed[NBR_OF_MOTORS];
extern const MotorPerifDef* motorMapCF21Brushless[NBR_OF_MOTORS];

/**
 * Test sound tones
 */
extern const float testsound[NBR_OF_MOTORS];
/*** Public interface ***/

/**
 * Initialisation. Will set all motors ratio to 0%
 */
void motorsInit(const MotorPerifDef** motorMapSelect);

/**
 * DeInitialisation. Reset to default
 */
void motorsDeInit(const MotorPerifDef** motorMapSelect);

/**
 * Test of the motor modules. The test will spin each motor very short in
 * the sequence M1 to M4.
 */
bool motorsTest(void);

/**
 * Stops all the motors.
 */
void motorsStop();
/*
 * Enable PWM output for all motors
 */
void motorsEnablePWM(void);

/**
 * Disable PWM output for all motors
 */
void motorsDisablePWM(void);

void motorsEnablePassthough(uint32_t id);

void motorsESCSetInput(uint32_t id);

void motorsESCSetOutput(uint32_t id);

void motorsESCSetHi(uint32_t id);

void motorsESCSetLo(uint32_t id);

int motorsESCIsHi(uint32_t id);

int motorsESCIsLo(uint32_t id);

/**
 * Send DSHOT for all motors at once. Must be prepared first with motorsPrepareDshot()
 */
void motorsBurstDshot();

/**
 * Set the PWM ratio of the motor 'id'
 */
void motorsSetRatio(uint32_t id, uint16_t ratio);

/**
 * Get the PWM ratio of the motor 'id'. Return -1 if wrong ID.
 */
int motorsGetRatio(uint32_t id);

/**
 * FreeRTOS Task to test the Motors driver
 */
void motorsTestTask(void* params);

/* Set PWM frequency for motor controller
 * This function will set all motors into a "beep"-mode,
 * each of the motor will turned on with a given ratio and frequency.
 * The higher the ratio the higher the given power to the motors.
 * ATTENTION: To much ratio can push your crazyflie into the air and hurt you!
 * Example:
 *     motorsBeep(true, 1000, (uint16_t)(72000000L / frequency)/ 20);
 *     motorsBeep(false, 0, 0); *
 * */
void motorsBeep(int id, bool enable, float frequency, float ratio);

/**
 * Retrieve the health test settings of the given motor. This allows us to use
 * different health test timings and PWM ratios for brushed and brushless motors.
 */
const MotorHealthTestDef* motorsGetHealthTestSettings(uint32_t id);

/**
 * @brief Utility function to calculate thrust (actually PWM ratio), compensated for the battery state
 * Note: both input and output may be outside the valid PWM range.
 *
 * @param id The id of the motor
 * @param ithrust The desired thrust
 * @param supplyVoltage The battery voltage
 * @return float The PWM ratio required to get the desired thrust given the battery state.
 */
float motorsCompensateBatteryVoltage(uint32_t id, float iThrust, float supplyVoltage);

#endif /* __MOTORS_H__ */
