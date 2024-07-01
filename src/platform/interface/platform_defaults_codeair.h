/**
 * ,---------,       ____  _ __
 * |  ,-^-,  |      / __ )(_) /_______________ _____  ___
 * | (  O  ) |     / __  / / __/ ___/ ___/ __ `/_  / / _ \
 * | / ,--´  |    / /_/ / / /_/ /__/ /  / /_/ / / /_/  __/
 *    +------`   /_____/_/\__/\___/_/   \__,_/ /___/\___/
 *
 * Crazyflie control firmware
 *
 * Copyright (C) 2022 Bitcraze AB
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
 *
 * platform_defaults_cf2.h - platform specific default values for the cf2 platform
 */

#pragma once

#ifndef __INCLUDED_FROM_PLATFORM_DEFAULTS__
    #pragma GCC error "Do not include this file directly, include platform_defaults.h instead."
#endif

// Pin Configuration
// todo: this could be its own file
//PA0, BMI088 INT_GYR
#define BMI088_INT_GYR_PORT GPIOA
#define BMI088_INT_GYR_PIN GPIO_Pin_0

//PA1, BMI088 INT_ACC
#define BMI088_INT_ACC_PORT GPIOA
#define BMI088_INT_ACC_PIN GPIO_Pin_1

//PA2, MOTOR4 PWM (TIM2_CH4)
#define MOTOR4_PORT GPIOA
#define MOTOR4_PIN GPIO_Pin_2

//PA3, PMW3901 (flow) MOTION
#define FLOW_MOTION_PORT GPIOA
#define FLOW_MOTION_PIN GPIO_Pin_3

//PA4, PMW3901 (flow) CS, SPI1_NSS
#define FLOW_CS_PORT GPIOA
#define FLOW_CS_PIN GPIO_Pin_4

//PA5, PMW3901 (flow) SCLK, SPI1_SCK
#define FLOW_SCLK_PORT GPIOA
#define FLOW_SCLK_PIN GPIO_Pin_5

//PA6, PMW3901 (flow) MISO, SPI1_MISO
#define FLOW_MISO_PORT GPIOA
#define FLOW_MISO_PIN GPIO_Pin_6

//PA7, PMW3901 (flow) MOSI, SPI1_MOSI
#define FLOW_MOSI_PORT GPIOA
#define FLOW_MOSI_PIN GPIO_Pin_7

//PA8, Sensors I2C SCL, I2C3_SCL
#define SENSORS_I2C_SCL_PORT GPIOA
#define SENSORS_I2C_SCL_PIN GPIO_Pin_8

//PA13, SWD SWIO
#define SWD_SWIO_PORT GPIOA
#define SWD_SWIO_PIN GPIO_Pin_13

//PA14, SWD SWCLK
#define SWD_SWCLK_PORT GPIOA
#define SWD_SWCLK_PIN GPIO_Pin_14

//PA15, MOTOR1 (TIM2_CHI1)
#define MOTOR1_PORT GPIOA
#define MOTOR1_PIN GPIO_Pin_15

//PB1, ESP_FLOW_CTL
#define ESP_FLOW_CTL_PORT GPIOB
#define ESP_FLOW_CTL_PIN GPIO_Pin_1

//PB3, SWD SWO
#define SWD_SWO_PORT GPIOB
#define SWD_SWO_PIN GPIO_Pin_3

//PB4, RANGE_TOP_SHUT
#define RANGE_TOP_SHUT_PORT GPIOB
#define RANGE_TOP_SHUT_PIN GPIO_Pin_4

//PB5, RANGE_FRONT_SHUT
#define RANGE_FRONT_SHUT_PORT GPIOB
#define RANGE_FRONT_SHUT_PIN GPIO_Pin_5

//PB6, RANGE_SCL (aka DECK_SCL), I2C1_SCL
#define DECK_SCL_PORT GPIOB
#define DECK_SCL_PIN GPIO_Pin_6

//PB7, RANGE_SDA (aka DECK_SDA), I2C1_SDA
#define DECK_SDA_PORT GPIOB
#define DECK_SDA_PIN GPIO_Pin_7

//PB9, MOTOR2, TIM4_CH4
#define MOTOR2_PORT GPIOB
#define MOTOR2_PIN GPIO_Pin_9

//PB10, ESP_RX, USART3_TX
#define ESP_RX_PORT GPIOB
#define ESP_RX_PIN GPIO_Pin_10

//PB11, ESP_TX, USART3_RX
#define ESP_TX_PORT GPIOB
#define ESP_TX_PIN GPIO_Pin_11

//PC3, INT_BARO
#define INT_BARO_PORT GPIOC
#define INT_BARO_PIN GPIO_Pin_3

//PC4, INT_COMPASS
#define INT_COMPASS_PORT GPIOC
#define INT_COMPASS_PIN GPIO_Pin_4

//PC5, RANGE_BOT_SHUT
#define RANGE_BOT_SHUT_PORT GPIOC
#define RANGE_BOT_SHUT_PIN GPIO_Pin_5

//PC6, MOTOR3, TIM3_CH1
#define MOTOR3_PORT GPIOC
#define MOTOR3_PIN GPIO_Pin_6

//PC9, SENSORS_SDA, I2C3_SDA
#define SENSORS_I2C_SDA_PORT GPIOC
#define SENSORS_I2C_SDA_PIN GPIO_Pin_9

//PH0, OSC_OUT

//PH1, OSC_IN

//Sensors I2C Configuration
#define SENSORS_I2C_PORT I2C3
#define SENSORS_I2C_SCL_PIN_SOURCE GPIO_PinSource8
#define SENSORS_I2C_SCL_PERIF RCC_AHB1Periph_GPIOA
#define SENSORS_I2C_SDA_PIN_SOURCE GPIO_PinSource9
#define SENSORS_I2C_SDA_PERIF RCC_AHB1Periph_GPIOC
#define SENSORS_I2C_PERIPH RCC_APB1Periph_I2C3
#define SENSORS_I2C_EV_IRQ I2C3_EV_IRQn
#define SENSORS_I2C_EV_IRQ_HANDLER I2C3_EV_IRQHandler
#define SENSORS_I2C_ER_IRQ I2C3_ER_IRQn
#define SENSORS_I2C_ER_IRQ_HANDLER I2C3_ER_IRQHandler
#define SENSORS_I2C_AF GPIO_AF_I2C3

#define SENSORS_I2C_DMA_PERIPH  RCC_AHB1Periph_DMA1
#define SENSORS_I2C_DMA_STREAM DMA1_Stream2
#define SENSORS_I2C_DMA_CHANNEL DMA_Channel_3
#define SENSORS_I2C_DMA_IRQ DMA1_Stream2_IRQn
#define SENSORS_I2C_DMA_IRQ_HANDLER DMA1_Stream2_IRQHandler
#define SENSORS_I2C_DMA_TC_FLAG DMA_FLAG_TCIF2
#define SENSORS_I2C_DMA_TE_FLAG DMA_FLAG_TEIF2

#define DECK_I2C_PORT I2C1
#define DECK_I2C_PERIPH RCC_APB1Periph_I2C1
#define DECK_I2C_EV_IRQ I2C1_EV_IRQn
#define DECK_I2C_EV_IRQ_HANDLER I2C1_EV_IRQHandler
#define DECK_I2C_ER_IRQ I2C1_ER_IRQn
#define DECK_I2C_ER_IRQ_HANDLER I2C1_ER_IRQHandler
#define DECK_I2C_SCL_PERIF RCC_AHB1Periph_GPIOB
#define DECK_I2C_SCL_PIN_SOURCE GPIO_PinSource6
#define DECK_I2C_SDA_PERIF RCC_AHB1Periph_GPIOB
#define DECK_I2C_SDA_PIN_SOURCE GPIO_PinSource7
#define DECK_I2C_AF GPIO_AF_I2C1

#define DECK_I2C_DMA_PERIPH  RCC_AHB1Periph_DMA1
#define DECK_I2C_DMA_STREAM DMA1_Stream0
#define DECK_I2C_DMA_CHANNEL DMA_Channel_1
#define DECK_I2C_DMA_IRQ DMA1_Stream0_IRQn
#define DECK_I2C_DMA_IRQ_HANDLER DMA1_Stream0_IRQHandler
#define DECK_I2C_DMA_TC_FLAG DMA_FLAG_TCIF0
#define DECK_I2C_DMA_TE_FLAG DMA_FLAG_TEIF0

//SYSLINK UART Definitions
#define UARTSLK_TYPE             USART3
#define UARTSLK_PERIF            RCC_APB1Periph_USART3
#define ENABLE_UARTSLK_RCC       RCC_APB1PeriphClockCmd
#define UARTSLK_IRQ              USART3_IRQn
#define UARTSLK_IRQHANDLER       USART3_IRQHandler

#define UARTSLK_DMA_TYPE         RCC_AHB1Periph_DMA1

#define UARTSLK_DMA_TX_IRQ       DMA1_Stream3_IRQn
#define UARTSLK_DMA_TX_IRQ_HANDLER DMA1_Stream3_IRQHandler
#define UARTSLK_DMA_TX_STREAM    DMA1_Stream3
#define UARTSLK_DMA_TX_CH        DMA_Channel_4
#define UARTSLK_DMA_TX_FLAG_TCIF DMA_FLAG_TCIF3

#define UARTSLK_DMA_RX_IRQ       DMA1_Stream1_IRQn
#define UARTSLK_DMA_RX_STREAM    DMA1_Stream1
#define UARTSLK_DMA_RX_CH        DMA_Channel_4
#define UARTSLK_DMA_RX_FLAG_TCIF DMA_FLAG_TCIF1

#define UARTSLK_GPIO_PERIF       RCC_AHB1Periph_GPIOB
#define UARTSLK_GPIO_PORT        GPIOB
#define UARTSLK_GPIO_TX_PIN      GPIO_Pin_10
#define UARTSLK_GPIO_RX_PIN      GPIO_Pin_11
#define UARTSLK_GPIO_AF_TX_PIN   GPIO_PinSource10
#define UARTSLK_GPIO_AF_RX_PIN   GPIO_PinSource11
#define UARTSLK_GPIO_AF_TX       GPIO_AF_USART3
#define UARTSLK_GPIO_AF_RX       GPIO_AF_USART3

#define UARTSLK_TXEN_PERIF       RCC_AHB1Periph_GPIOB
#define UARTSLK_TXEN_PORT        GPIOB
#define UARTSLK_TXEN_PIN         GPIO_Pin_1
#define UARTSLK_TXEN_EXTI        EXTI_Line1
#define UARTSLK_TXEN_EXTI_IRQ    EXTI1_IRQn
#define UARTSLK_TXEN_EXTI_CALLBACK EXTI1_Callback

//UART1 (debug/deck expansion) configuration
#define UART1_TYPE             UART4
#define UART1_PERIF            RCC_APB1Periph_UART4
#define ENABLE_UART1_RCC       RCC_APB1PeriphClockCmd
#define UART1_IRQ              UART4_IRQn
#define UART1_IRQHANDLER       UART4_IRQHandler

//UART1 TX DMA Configuration
#define UART1_DMA_IRQ          DMA1_Stream4_IRQn
#define UART1_DMA_STREAM       DMA1_Stream4
#define UART1_DMA_CH           DMA_Channel_4
#define UART1_DMA_FLAG_TCIF    DMA_FLAG_TCIF4

#define UART1_GPIO_RX_PORT     GPIOC
#define UART1_GPIO_RX_PERIF    RCC_AHB1Periph_GPIOC
#define UART1_GPIO_RX_PIN      GPIO_Pin_11
#define UART1_GPIO_AF_RX_PIN   GPIO_PinSource11

#define UART1_GPIO_TX_PORT        GPIOC
#define UART1_GPIO_TX_PERIF    RCC_AHB1Periph_GPIOC
#define UART1_GPIO_TX_PIN      GPIO_Pin_10
#define UART1_GPIO_AF_TX_PIN   GPIO_PinSource10

#define UART1_GPIO_AF       GPIO_AF_UART4

//UART2 (deck) configuration
#define UART2_TYPE             UART5
#define UART2_PERIF            RCC_APB1Periph_UART5
#define ENABLE_UART2_RCC       RCC_APB1PeriphClockCmd
#define UART2_IRQ              UART5_IRQn
#define UART2_IRQHANDLER       UART5_IRQHandler

//UART2 TX DMA Configuration
#define UART2_DMA_BUFFER_SIZE  128
#define UART2_DMA_IRQ          DMA1_Stream7_IRQn
#define UART2_DMA_STREAM       DMA1_Stream7
#define UART2_DMA_CH           DMA_Channel_4
#define UART2_DMA_FLAG_TCIF    DMA_FLAG_TCIF7

#define UART2_GPIO_RX_PORT     GPIOD
#define UART2_GPIO_RX_PERIF    RCC_AHB1Periph_GPIOD
#define UART2_GPIO_RX_PIN      GPIO_Pin_2
#define UART2_GPIO_AF_RX_PIN   GPIO_PinSource2

#define UART2_GPIO_TX_PORT     GPIOC
#define UART2_GPIO_TX_PERIF    RCC_AHB1Periph_GPIOC
#define UART2_GPIO_TX_PIN      GPIO_Pin_12
#define UART2_GPIO_AF_TX_PIN   GPIO_PinSource12

#define UART2_GPIO_AF          GPIO_AF_UART5

//Sensor Interrupts Configuration
#define BMI088_INT_GYR_EXTI_LINE EXTI_Line0
#define BMI088_INT_GYR_EXTI_PORT_SOURCE EXTI_PortSourceGPIOA
#define BMI088_INT_GYR_EXTI_PIN_SOURCE EXTI_PinSource0
#define BMI088_INT_GYR_EXTI_IRQ EXTI0_IRQn
#define BMI088_INT_GYR_EXTI_IRQ_CALLBACK EXTI0_Callback

//Deck (flow) SPI configuration
#define SPI                     SPI1
#define SPI_CLK                 RCC_APB2Periph_SPI1
#define SPI_CLK_INIT            RCC_APB2PeriphClockCmd
#define SPI_IRQ_HANDLER         SPI1_IRQHandler
#define SPI_IRQn                SPI1_IRQn

#define SPI_SCK_PIN             GPIO_Pin_5
#define SPI_SCK_GPIO_PORT       GPIOA
#define SPI_SCK_GPIO_CLK        RCC_AHB1Periph_GPIOA
#define SPI_SCK_SOURCE          GPIO_PinSource5
#define SPI_SCK_AF              GPIO_AF_SPI1

#define SPI_MISO_PIN            GPIO_Pin_6
#define SPI_MISO_GPIO_PORT      GPIOA
#define SPI_MISO_GPIO_CLK       RCC_AHB1Periph_GPIOA
#define SPI_MISO_SOURCE         GPIO_PinSource6
#define SPI_MISO_AF             GPIO_AF_SPI1

#define SPI_MOSI_PIN            GPIO_Pin_7
#define SPI_MOSI_GPIO_PORT      GPIOA
#define SPI_MOSI_GPIO_CLK       RCC_AHB1Periph_GPIOA
#define SPI_MOSI_SOURCE         GPIO_PinSource7
#define SPI_MOSI_AF             GPIO_AF_SPI1

#define SPI_DMA_IRQ_PRIO        (NVIC_HIGH_PRI)
#define SPI_DMA                 DMA2
#define SPI_DMA_CLK             RCC_AHB1Periph_DMA2
#define SPI_DMA_CLK_INIT        RCC_AHB1PeriphClockCmd

#define SPI_TX_DMA_STREAM       DMA2_Stream5
#define SPI_TX_DMA_IRQ          DMA2_Stream5_IRQn
#define SPI_TX_DMA_IRQHandler   DMA2_Stream5_IRQHandler
#define SPI_TX_DMA_CHANNEL      DMA_Channel_3
#define SPI_TX_DMA_FLAG_TCIF    DMA_FLAG_TCIF5

#define SPI_RX_DMA_STREAM       DMA2_Stream0
#define SPI_RX_DMA_IRQ          DMA2_Stream0_IRQn
#define SPI_RX_DMA_IRQHandler   DMA2_Stream0_IRQHandler
#define SPI_RX_DMA_CHANNEL      DMA_Channel_3
#define SPI_RX_DMA_FLAG_TCIF    DMA_FLAG_TCIF0

//Move LED pins onto unsed STM32 pins todo: LEDs are driven by ESP, add support for indicating status
#define LED_GPIO_PERIF   (RCC_AHB1Periph_GPIOC | RCC_AHB1Periph_GPIOD)

//D2 unused, leave it there
#define LED_GPIO_PORT_BLUE  GPIOD
#define LED_GPIO_BLUE_L  GPIO_Pin_2
#define LED_POL_BLUE_L   LED_POL_POS

//C1 unused, leave it there
#define LED_GPIO_PORT    GPIOC
#define LED_GPIO_GREEN_L GPIO_Pin_1
#define LED_POL_GREEN_L  LED_POL_NEG

//C0 unused, leave it there
#define LED_GPIO_RED_L   GPIO_Pin_0
#define LED_POL_RED_L    LED_POL_NEG

//C2 unused, leave it there
#define LED_GPIO_GREEN_R GPIO_Pin_2
#define LED_POL_GREEN_R  LED_POL_NEG

//C3 is INT_BARO, move RED_R to C7
#define LED_GPIO_RED_R   GPIO_Pin_7
#define LED_POL_RED_R    LED_POL_NEG

// Defines for default values in the CodeAIR platform
#define DEVICE_TYPE_STRING_FORCE CA10

// Default values for battery limits
#define DEFAULT_BAT_LOW_VOLTAGE                   3.2f
#define DEFAULT_BAT_CRITICAL_LOW_VOLTAGE          3.0f
#define DEFAULT_BAT_LOW_DURATION_TO_TRIGGER_SEC   5

// Default value for system shutdown in minutes after radio silence.
// Requires kbuild config ENABLE_AUTO_SHUTDOWN to be activated.
#define DEFAULT_SYSTEM_SHUTDOWN_TIMEOUT_MIN       5

// Drone physical constants
// m, radial distance from center to motor
#define ARM_LENGTH  0.046f
// kg
#define CF_MASS     0.055f

// IMU alignment Euler rotation
// we are rotated 180 degrees relative to the cf2
#define IMU_PHI     0.0f
#define IMU_THETA   0.0f
#define IMU_PSI     180.0f

//todo magnetic sensor alignment variables

// Default PID gains
#define PID_ROLL_RATE_KP  250.0
#define PID_ROLL_RATE_KI  500.0
#define PID_ROLL_RATE_KD  2.5
#define PID_ROLL_RATE_KFF 0.0
#define PID_ROLL_RATE_INTEGRATION_LIMIT    33.3

#define PID_PITCH_RATE_KP  250.0
#define PID_PITCH_RATE_KI  500.0
#define PID_PITCH_RATE_KD  2.5
#define PID_PITCH_RATE_KFF 0.0
#define PID_PITCH_RATE_INTEGRATION_LIMIT   33.3

#define PID_YAW_RATE_KP  120.0
#define PID_YAW_RATE_KI  16.7
#define PID_YAW_RATE_KD  0.0
#define PID_YAW_RATE_KFF 0.0
#define PID_YAW_RATE_INTEGRATION_LIMIT     166.7

#define PID_ROLL_KP  6.0
#define PID_ROLL_KI  3.0
#define PID_ROLL_KD  0.0
#define PID_ROLL_KFF 0.0
#define PID_ROLL_INTEGRATION_LIMIT    20.0

#define PID_PITCH_KP  6.0
#define PID_PITCH_KI  3.0
#define PID_PITCH_KD  0.0
#define PID_PITCH_KFF 0.0
#define PID_PITCH_INTEGRATION_LIMIT   20.0

#define PID_YAW_KP  6.0
#define PID_YAW_KI  1.0
#define PID_YAW_KD  0.35
#define PID_YAW_KFF 0.0
#define PID_YAW_INTEGRATION_LIMIT     360.0

#define PID_VEL_X_KP 25.0f
#define PID_VEL_X_KI 1.0f
#define PID_VEL_X_KD 0.0f
#define PID_VEL_X_KFF 0.0f

#define PID_VEL_Y_KP 25.0f
#define PID_VEL_Y_KI 1.0f
#define PID_VEL_Y_KD 0.0f
#define PID_VEL_Y_KFF 0.0f

#define PID_VEL_Z_KP 25.0f
#define PID_VEL_Z_KI 15.0f
#define PID_VEL_Z_KD 0.0f
#define PID_VEL_Z_KFF 0.0f

#define PID_VEL_Z_KP_BARO_Z_HOLD 3.0f
#define PID_VEL_Z_KI_BARO_Z_HOLD 1.0f
#define PID_VEL_Z_KD_BARO_Z_HOLD 1.5f
#define PID_VEL_Z_KFF_BARO_Z_HOLD 0.0f

#define PID_VEL_ROLL_MAX 20.0f
#define PID_VEL_PITCH_MAX 20.0f
#define PID_VEL_THRUST_BASE 36000.0f
#define PID_VEL_THRUST_BASE_BARO_Z_HOLD 38000.0f
#define PID_VEL_THRUST_MIN 18000.0f //at full battery voltage, 20000 was too much and caused the drone to skitter around

#define PID_POS_X_KP 2.0f
#define PID_POS_X_KI 0.0f
#define PID_POS_X_KD 0.0f
#define PID_POS_X_KFF 0.0f

#define PID_POS_Y_KP 2.0f
#define PID_POS_Y_KI 0.0f
#define PID_POS_Y_KD 0.0f
#define PID_POS_Y_KFF 0.0f

#define PID_POS_Z_KP 2.0f
#define PID_POS_Z_KI 0.5f
#define PID_POS_Z_KD 0.0f
#define PID_POS_Z_KFF 0.0f

#define PID_POS_VEL_X_MAX 1.0f
#define PID_POS_VEL_Y_MAX 1.0f
#define PID_POS_VEL_Z_MAX 1.0f
