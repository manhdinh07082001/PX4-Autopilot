/****************************************************************************
 *
 *   Copyright (c) 2021 PX4 Development Team. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 * 3. Neither the name PX4 nor the names of its contributors may be
 *    used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file board_config.h
 *
 * Board internal definitions
 */

#pragma once

/****************************************************************************************************
 * Included Files
 ****************************************************************************************************/

#include <px4_platform_common/px4_config.h>
#include <nuttx/compiler.h>
#include <stdint.h>

#include <stm32_gpio.h>

/****************************************************************************************************
 * Definitions
 ****************************************************************************************************/

/* Parameters are stored in the last internal flash sector, no FRAM or microSD card needed */
#define FLASH_BASED_PARAMS

/* Board: MCUDev DevEBox STM32H7XX_M (STM32H743VIT6, 25 MHz HSE) on a custom
 * quadcopter carrier board. Pin assignment: quadcopter_prj
 * hardware/01_fc_carrier/PINOUT.md (Rev A).
 */

/* LEDs
 *
 * The carrier only has power LEDs and the DevEBox user LED D2 (PA1) is shared
 * with ESC output M2, so there are no software controlled status LEDs.
 * led.c skips entries that are 0.
 */

#define GPIO_nLED_BLUE          0
#define GPIO_nLED_GREEN         0


/*
 * ADC channels
 *
 * These are the channel numbers of the ADCs of the microcontroller that
 * can be used by the Px4 Firmware in the adc driver
 */

/* ADC defines to be used in sensors.cpp to read from a particular channel */
#define ADC1_CH(n)                  (n)

/* Define GPIO pins used as ADC N.B. Channel numbers must match below  */
#define PX4_ADC_GPIO  \
	/* PC0  */  GPIO_ADC123_INP10, \
	/* PC1  */  GPIO_ADC123_INP11

/* Define Channel numbers must match above GPIO pin IN(n)*/
#define ADC_BATTERY_VOLTAGE_CHANNEL     /* PC0  */  ADC1_CH(10)
#define ADC_BATTERY_CURRENT_CHANNEL     /* PC1  */  ADC1_CH(11)

#define ADC_CHANNELS \
	((1 << ADC_BATTERY_VOLTAGE_CHANNEL) | \
	 (1 << ADC_BATTERY_CURRENT_CHANNEL))


/* Battery voltage divider and A per V.
 * Defaults for a common analog power module; calibrate in QGroundControl
 * (BAT1_V_DIV, BAT1_A_PER_V) once the real power module is chosen.
 */
#define BOARD_BATTERY1_V_DIV         (11.0f)
#define BOARD_BATTERY1_A_PER_V       (40.0f)


/* PWM
 *
 * 4 ESC outputs on TIM5 CH1..CH4 (PA0..PA3), DShot capable.
 */
#define DIRECT_PWM_OUTPUT_CHANNELS   4
#define DIRECT_INPUT_TIMER_CHANNELS  4

#define BOARD_HAS_PWM  DIRECT_PWM_OUTPUT_CHANNELS


/* Ultrasonic rangefinder SRF05
 *
 * PE5 TRIG (3.3 V out), PE6 ECHO (5 V echo through a 10k/20k divider).
 */
#define GPIO_ULTRASOUND_TRIGGER /* PE5 */ (GPIO_OUTPUT|GPIO_PUSHPULL|GPIO_SPEED_2MHz|GPIO_OUTPUT_CLEAR|GPIO_PORTE|GPIO_PIN5)
#define GPIO_ULTRASOUND_ECHO    /* PE6 */ (GPIO_INPUT|GPIO_FLOAT|GPIO_PORTE|GPIO_PIN6)


/* USB OTG FS
 *
 * The DevEBox ties USB-C VBUS directly to its 5V rail, so there is no VBUS
 * sense pin. GPIO_OTGFS_VBUS is pointed at the K1 button pin (PE3, button to
 * GND) with the internal pull-up so board_read_VBUS_state() reports USB as
 * present and cdcacm_autostart brings up /dev/ttyACM0. Holding K1 makes it
 * read as "no USB".
 */
#define BOARD_USB_VBUS_SENSE_DISABLED   1
#define GPIO_OTGFS_VBUS         /* PE3 */ (GPIO_INPUT|GPIO_PULLUP|GPIO_PORTE|GPIO_PIN3)


/* High-resolution timer */
#define HRT_TIMER               2  /* use timer2 for the HRT */
#define HRT_TIMER_CHANNEL       1  /* use capture/compare channel 1 */


/* RC Serial port: USART6, SBUS receiver on PC7 (RX). PC6 (TX) is not connected on the carrier. */
#define RC_SERIAL_PORT          "/dev/ttyS4"
#define BOARD_SUPPORTS_RC_SERIAL_PORT_OUTPUT


/* SD Card (DevEBox microSD slot on SDMMC1, no card detect) */
#define SDIO_SLOTNO             0  /* Only one slot */
#define SDIO_MINOR              0

/* This board provides a DMA pool and APIs */
#define BOARD_DMA_ALLOC_POOL_SIZE 5120

/* This board provides the board_on_reset interface */
#define BOARD_HAS_ON_RESET 1


#define PX4_GPIO_INIT_LIST { \
		PX4_ADC_GPIO, \
		GPIO_ULTRASOUND_TRIGGER, \
	}

#define BOARD_ENABLE_CONSOLE_BUFFER

#define BOARD_NUM_IO_TIMERS 1


__BEGIN_DECLS

/****************************************************************************************************
 * Public Types
 ****************************************************************************************************/

/****************************************************************************************************
 * Public data
 ****************************************************************************************************/

#ifndef __ASSEMBLY__

/****************************************************************************************************
 * Public Functions
 ****************************************************************************************************/

/****************************************************************************
 * Name: stm32_sdio_initialize
 *
 * Description:
 *   Initialize SDIO-based MMC/SD card support
 *
 ****************************************************************************/

int stm32_sdio_initialize(void);

/****************************************************************************************************
 * Name: stm32_spiinitialize
 *
 * Description:
 *   Called to configure SPI chip select GPIO pins for the board.
 *
 ****************************************************************************************************/

extern void stm32_spiinitialize(void);

extern void stm32_usbinitialize(void);

extern void board_peripheral_reset(int ms);

#include <px4_platform_common/board_common.h>

#endif /* __ASSEMBLY__ */

__END_DECLS
