#include <stdint.h>
#include <stdio.h>
#include "myfunc.h"
#include "myconfig.h"
#include "esp_attr.h"
#include "esp_log.h"

static const char *TAG = "FUNC";
void LED_OFF()
{
	//Apaga los leds RGB
    GPIO_W1TC |= _BIT(LED_R) | _BIT(LED_G) | _BIT(LED_B);
}

void timer_set_period(uint32_t period)
{
	T0CONFIG &= ~(1 << 31);	//Detiene el timer
    T0ALARMLO = period;		//Carga el nuevo periodo
    T0ALARMHI = 0;			
    T0LOADLO = 0; T0LOADHI = 0; //Carga un valor inicial de 0
    T0LOAD   = 1;            
    T0CONFIG |= (1 << 10);   
    T0CONFIG |= (1 << 31);  //Reconfigura e inicia el timer 
}

void program_state(volatile bool *standby, volatile bool *reset, volatile bool *running, uint32_t btn1_count, uint32_t btn2_count)
{
	//Chequeo de los estados de los botones para impresiones y cambios de parpadeo del LED status
	if(*standby == true && *reset == true) 
	{
		LED_OFF();
		ESP_LOGI(TAG,"Reiniciando cuentas...");
		timer_set_period(SLOW_PERIOD);
		ESP_LOGI(TAG,"Estado: Standby");
		*reset = false;
		*running = false;
		return;
	}

	if(*standby == true && *running == true && (btn1_count != 0 || btn2_count != 0))
	{	
		if(T0ALARMLO != FAST_PERIOD)	//Solo en la transición Standby -> Running
		{
			timer_set_period(FAST_PERIOD);
			ESP_LOGI(TAG,"Estado: Running");
		}	
		*running = false;
		return;
	}	
}

static void set_rgb(bool r, bool g, bool b)
{
	uint32_t on  = (r ? _BIT(LED_R) : 0) | (g ? _BIT(LED_G) : 0) | (b ? _BIT(LED_B) : 0);
	uint32_t off = (_BIT(LED_R) | _BIT(LED_G) | _BIT(LED_B)) & ~on;
	GPIO_W1TS = on;
	GPIO_W1TC = off;
}
//Control de resultados de cuentas de los botones
void led_rgb(uint32_t *count_1, uint32_t *count_2, volatile bool *write_led1, volatile bool *write_led2)
{
	if(*write_led1)
	{
		*write_led1 = false;
		if(*count_1 == 2)
		{
			ESP_LOGI(TAG, "---RGB CYAN---");
			set_rgb(0,1,1);
		}
	}	
	if(*write_led2)
	{
		*write_led2 = false;
		if(*count_2 == 1)
		{
			ESP_LOGI(TAG, "---RGB MAGENTA---");
			set_rgb(1,0,1);
		}
		if(*count_2 == 2)
		{
			ESP_LOGI(TAG, "---RGB AMARILLO---");
			set_rgb(1,1,0);
		}
	}
}