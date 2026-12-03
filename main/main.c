/**
 * @file main.c
 * @brief Componente principal del U1_Lab
 * @note  sixeven
 * @author Saul Velo Loya
*/

#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "myconfig.h"
#include "myfunc.h"
static const char *TAG = "MAIN";

#define DEBOUNCE 25
//Handle ESP timer
static esp_timer_handle_t esp_timer_h;

volatile bool system_standby 	= false;
volatile bool reset_standby 	= false;
volatile bool running_standby 	= false;
volatile bool power_on 			= false;
volatile bool power_off 		= false;
volatile bool power_hold 		= false;
volatile bool write_led1 		= false;
volatile bool write_led2 		= false;

static volatile int led_state = 0;

static uint32_t btn1_count = 0; 
static uint32_t btn2_count = 0; 

static void IRAM_ATTR BTN_isr(uint32_t pin, volatile uint32_t *count, volatile bool *write_led, uint32_t *lastInterruptTime)
{
	//Se limpia el bit del registro de estado para evitar que se atore en la interrupción
	GPIO_STATUS_W1TC = _BIT(pin);
 
	//Debounce de BTN
	uint32_t InterruptTime = (uint32_t)(esp_timer_get_time() / 1000);
	if(InterruptTime - *lastInterruptTime < DEBOUNCE) return;
	*lastInterruptTime = InterruptTime;
 
	if(((GPIO_IN >> pin) & 0x01) == 0)
	{
		//Se mantiene el conteo hacia los 3 segundos mienstras se mantenga presionado el botón
		power_hold = false;
		esp_timer_stop(esp_timer_h);
		esp_timer_start_once(esp_timer_h, HOLD_TIME);
	}
	else
	{
		//Si se suelta el botón se reinicia la cuenta de los 3 segundos
		esp_timer_stop(esp_timer_h);
		if(system_standby && !power_hold)
		{
			(*count)++;
			if(*count >= 3)
			{
				*count = 0;
				reset_standby = true;
			}
			else
			{
				running_standby = true;
				*write_led = true;
			}
		}
	}
}
static void IRAM_ATTR BTN1_isr(void *arg)
{
	static uint32_t lastInterruptTime = 0;
	BTN_isr(BTN1, &btn1_count, &write_led1, &lastInterruptTime);
}

static void IRAM_ATTR BTN2_isr(void *arg)
{
	static uint32_t lastInterruptTime = 0;
	BTN_isr(BTN2, &btn2_count, &write_led2, &lastInterruptTime);
}


static void IRAM_ATTR timer0_isr(void *arg)
{
   TIMG0_INT_CLR = _BIT(0); // Limpia la interrución 
   T0CONFIG |= (1<<10); 	// Rehabilita la interrución 

   //Blink del led status
   if(GPIO_OUT & _BIT(LED_STATUS))
	GPIO_W1TC = _BIT(LED_STATUS);
   else
	GPIO_W1TS = _BIT(LED_STATUS);
}

//Callback del esp_timer
static void timer_cb(void *arg)
{
	if(((GPIO_IN >> BTN1) & 0x01) && ((GPIO_IN >> BTN2) & 0x01)) return;
	power_hold = true;
	if(system_standby == true)
	{
		system_standby = false;
		power_off = true;
	}
	else
	{
		system_standby = true;
		power_on = true;
	}
}

static void power_states(void)
{
	if(power_off)
	{
		power_off = false;
		reset_standby = false;
		running_standby = false;
		write_led1 = false;
		write_led2 = false;
		//Se detiene el timer y el LED de estado se apaga
		T0CONFIG &= ~(1 << 31);
		T0CONFIG &= ~(1 << 10);
		TIMG0_INT_CLR = _BIT(0);
		GPIO_W1TC = _BIT(LED_STATUS);
		LED_OFF();
		btn1_count = 0;
		btn2_count = 0;
		ESP_LOGI(TAG, "Apagando Sistema");
	}
	else if(power_on)
	{
		power_on = false;
		running_standby = false;
		btn1_count = 0;
		btn2_count = 0;
		LED_OFF();
		GPIO_W1TS = _BIT(LED_STATUS);	//El LED de estado se habilida junto con su blink 
		timer_set_period(SLOW_PERIOD);	
		ESP_LOGI(TAG, "Sistema iniciado... Estado: Standby");
	}
}
static void menu()
{
	//Menú
	ESP_LOGI(TAG, "\n\t\t   		   ------ BIENVENIDO ------ \n\
	\t\t // Presiona 3 segundos cualquier boton para iniciar //\n\
	\t\t //    	       Funcionamiento:            // \n\
	\t\t //    -- 1 Click Rojo: Color Cyan        // \n\
	\t\t //    -- 2 Clicks Rojo: Color Amarillo   // \n\
	\t\t //    -- 2 Clicks Azul: Color Violeta    // \n\
	\t\t //    -- 3 Clicks Seguidos: Reinicio     // \n\
	\t\t //    -- Mantener 3 segundos: Apagado    // \n\
	\t\t //    Interfaz por : Saul Velo Loya      // \n\t\t"); 
}
void app_main(void)
{
	init_gpio();	
	ESP_ERROR_CHECK(init_ISR(BTN1_isr, BTN2_isr));
	ESP_ERROR_CHECK(init_timer(timer0_isr));
	ESP_ERROR_CHECK(esp_timer_config(timer_cb, &esp_timer_h));
	LED_OFF();
	menu();
	while(true)
	{	
		power_states();
		if(reset_standby)
		{
			btn1_count = 0;
			btn2_count = 0;
		}
		program_state(&system_standby, &reset_standby, &running_standby, btn1_count, btn2_count);
		led_rgb(&btn1_count, &btn2_count, &write_led1, &write_led2);
		vTaskDelay(pdMS_TO_TICKS(10));
	}
}