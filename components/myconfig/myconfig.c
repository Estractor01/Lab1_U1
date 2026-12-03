#include <stdio.h>
#include "myconfig.h"

#include <stdint.h>
#include "esp_err.h"
#include "esp_log.h"
#include "esp_intr_types.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "esp_intr_alloc.h"

static const char *TAG = "CONFIG";

void init_gpio()
{
 	//Configuración de Hardware
	//Salidas
	GPIO_ENABLE_W1TS |= _BIT(LED_STATUS); //gpio_enable Led en GPIO2 fisicamente se estación el BIT 1 como alto para habilitarlo pero los demás permanecen igual
	GPIO_OUT &=  ~_BIT(LED_STATUS);//gpio_ out Led apagado, se pone en bajo el BIT 1

	//Salidas RGB IOMUX
	IOMUX_12 &= ~(MCU_SEL_MASK | FUN_IE | FUN_WPU | FUN_WPD);	
	IOMUX_12 |= MCU_SEL;
	IOMUX_13 &= ~(MCU_SEL_MASK | FUN_IE | FUN_WPU | FUN_WPD);	
	IOMUX_13 |= MCU_SEL;
	IOMUX_14 &= ~(MCU_SEL_MASK | FUN_IE | FUN_WPU | FUN_WPD);	
	IOMUX_14 |= MCU_SEL;
	
	GPIO_ENABLE_W1TS = _BIT(LED_R) | _BIT(LED_G) | _BIT(LED_B);
	GPIO_W1TC        = _BIT(LED_R) | _BIT(LED_G) | _BIT(LED_B);

	//Entradas
	GPIO_ENABLE_W1TC |= _BIT(BTN1); //gpio_enable_w1tc Para asegurar que no sea salida 
	IOMUX_18 		 |= (FUN_WPU|FUN_IE|MCU_SEL); //iomux_gpio18 Aquí se configura la resistencia de PULL, configuración de entrada y enable
	GPIO_ENABLE_W1TC |= _BIT(BTN2); //gpio_enable_w1tc Para asegurar que no sea salida 
	IOMUX_19 		 |= (FUN_WPU|FUN_IE|MCU_SEL); //iomux_gpio19 Aquí se configura la resistencia de PULL, configuración de entrada y enable

	GPIO_PIN18_REG &= ~(0xF << 7);
	GPIO_PIN18_REG |= (3 << 7);
	GPIO_PIN18_REG |= (1 << 15);

	GPIO_PIN19_REG &= ~(0xF << 7);
	GPIO_PIN19_REG |= (3 << 7);
	GPIO_PIN19_REG |= (1 << 15);

}
esp_err_t init_ISR(gpio_isr_t isr_handler_1, gpio_isr_t isr_handler_2)
{
	//Inicialización de las interrupciones
	esp_err_t err = gpio_install_isr_service(ESP_INTR_FLAG_IRAM);
	if(err != ESP_OK && err != ESP_ERR_INVALID_STATE)
	{
		ESP_LOGE(TAG, "Error al instalar el servicio ISR");
		return err;
	}
	err = gpio_isr_handler_add(BTN1, isr_handler_1, NULL);
	if (err != ESP_OK) return err;
	err = gpio_isr_handler_add(BTN2, isr_handler_2, NULL);
	return err;
//	esp_intr_alloc_intrstatus(
//		ETS_GPIO_INTR_SOURCE,
//		ESP_INTR_FLAG_SHARED | ESP_INTR_FLAG_IRAM,
//		(uint32_t)GPIO_STATUS,
//		_BIT(BTN1),
//		BTN1_isr,	
//		NULL,
//		&handle1
//	);
//	esp_intr_alloc_intrstatus(
//		ETS_GPIO_INTR_SOURCE,
//		ESP_INTR_FLAG_SHARED | ESP_INTR_FLAG_IRAM,
//		(uint32_t)GPIO_STATUS,
//		_BIT(BTN2),
//		BTN2_isr,	
//		NULL,
//		&handle2
//	);
}
esp_err_t init_timer(intr_handler_t handler)
{
    esp_err_t err=ESP_OK;
	T0CONFIG &= ~ (1<<31); //Deshabilitar el timer

	//COnfiguración de preescaler y su modo de fucionamiento
    uint32_t div = 0x50;
    T0CONFIG &= ~((0xFFFF << 13)); //Limpia los bits del divisor (28:13)
    T0CONFIG |= (div<<13) 		   //Carga el divisor	
             |  (1<<30)			   //Habilita la cuenta hacia arriba
             |  (1<<29)			   //Habilita el autoreload
			 |	(1<<11)			   //Habilita el LEVEL_INT_EN es decir la interrupción
			 |	(1<<10);		   //Habilita la alarma

    T0LOADLO = 0; //Carga un valor inicial de 0
    T0LOADHI = 0;
    T0LOAD   = 1;

    T0ALARMLO = 1000000; //Carga un periodo inicial de 1,000,000 ticks de 1us es decir 1 segundo
    T0ALARMHI = 0;

    TIMG0_INT_ENA |= (1<<0); //Habilita la interupció del timer 0

	//Configura la ISR
    err = esp_intr_alloc(
        ETS_TG0_T0_LEVEL_INTR_SOURCE,
        ESP_INTR_FLAG_IRAM,
        handler,
        NULL,
        NULL
    );
	if(err != ESP_OK)
	{
		ESP_LOGE(TAG, "Error al configurar interrupcion del timer");
	}
    return err;
}

esp_err_t esp_timer_config(esp_timer_cb_t callback, esp_timer_handle_t *handle)
{
    esp_err_t err = ESP_OK;
	//Configuración del esp_timer
	const esp_timer_create_args_t timer_api = 
	{
		.callback = callback,
		.name = "timer_0",
	};	
	err = esp_timer_create(&timer_api, handle);
	if(err != ESP_OK)
	{
		ESP_LOGE(TAG, "Error al configurar interrupcion");
	}
    return err;
}