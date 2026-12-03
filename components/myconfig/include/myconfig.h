#ifndef MYCONFIG_H
#define MYCONFIG_H

#include "esp_err.h"
#include "esp_intr_types.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#define HWREG32(x)			(*((volatile uint32_t *)(x)))

//GPIO
#define GPIO_OUT			(HWREG32(0x3FF44004))
#define GPIO_W1TS			(HWREG32(0x3FF44008))
#define GPIO_W1TC			(HWREG32(0x3FF4400C))
#define GPIO_ENABLE			(HWREG32(0x3FF44020))
#define GPIO_ENABLE_W1TS	(HWREG32(0x3FF44024))
#define GPIO_ENABLE_W1TC	(HWREG32(0x3FF44028))
#define GPIO_IN				(HWREG32(0x3FF4403C))

#define GPIO_PIN18_REG		(HWREG32(0x3FF440D0))
#define GPIO_PIN19_REG		(HWREG32(0x3FF440D4))
#define GPIO_STATUS 		(HWREG32(0x3FF44044))
#define GPIO_STATUS_W1TS	(HWREG32(0x3FF44048))
#define GPIO_STATUS_W1TC	(HWREG32(0x3FF4404C))
//IOMUX
#define IOMUX_05            (HWREG32(0x3FF4906C))
#define IOMUX_18			(HWREG32(0x3FF49070))
#define IOMUX_19			(HWREG32(0x3FF49074))
#define IOMUX_12			(HWREG32(0x3FF49034))
#define IOMUX_13			(HWREG32(0x3FF49038))
#define IOMUX_14			(HWREG32(0x3FF49030))
//TIMER
#define TIMG0_BASE     		0x3FF5F000
#define T0CONFIG 		 	(HWREG32(TIMG0_BASE + 0x000))
#define T0LO     		 	(HWREG32(TIMG0_BASE + 0x004))
#define T0HI     		 	(HWREG32(TIMG0_BASE + 0x008))
#define T0UPDATE 		 	(HWREG32(TIMG0_BASE + 0x00C))
#define T0ALARMLO		 	(HWREG32(TIMG0_BASE + 0x010))
#define T0ALARMHI		 	(HWREG32(TIMG0_BASE + 0x014))
#define T0LOADLO 		 	(HWREG32(TIMG0_BASE + 0x018))
#define T0LOADHI 		 	(HWREG32(TIMG0_BASE + 0x01C))
#define T0LOAD   		 	(HWREG32(TIMG0_BASE + 0x020))

#define TIMG0_INT_ENA 		(HWREG32(TIMG0_BASE + 0x098))
#define TIMG0_INT_RAW 		(HWREG32(TIMG0_BASE + 0x09C))
#define TIMG0_INT_ST  		(HWREG32(TIMG0_BASE + 0x0A0))
#define TIMG0_INT_CLR 		(HWREG32(TIMG0_BASE + 0x0A4))

//Mascaras para los registros
#define FUN_IE (1UL<<9)
#define MCU_SEL (1UL<<13)
#define FUN_WPD (1UL<<7)
#define FUN_WPU (1UL<<8)
#define _BIT(X) (1UL<<X)

//Declaración de constantes
#define BTN1 18
#define BTN2 19
#define LED_STATUS 5
#define LED_R 12
#define LED_G 13
#define LED_B 14
#define HOLD_TIME 1500000
#define SLOW_PERIOD 1000000
#define FAST_PERIOD 250000

//Mascara de bists de MCU
#define MCU_SEL_MASK (_BIT(12) | _BIT(13) | _BIT(14))
void init_gpio();
esp_err_t init_timer(intr_handler_t handler);
esp_err_t init_ISR(gpio_isr_t isr_handler_1, gpio_isr_t isr_handler_2);
esp_err_t esp_timer_config(esp_timer_cb_t callback, esp_timer_handle_t *handle);
#endif