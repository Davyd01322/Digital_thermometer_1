#include <stdbool.h>

// Nossas bibliotecas
#include "cmper.h"
#include "controlmodule.h"
#include "gpio.h"
#include "i2c.h"
#include "intc.h"
#include "rtc.h"
#include "uart.h"
#include "watchdog.h"

#define TARGET_TEMP 30

// Variaveis globais
bool led_status_1 = false, led_status_2 = false;
static short int max = -1000, min = 1000;
static short int temp = 0;

// Funções auxiliares
void int_to_str(short int f,char *c);
void delay(int limite);	
void led_on(int i);
void led_on(int i);
void print_time(void);
void i2c_setup(void);
void gpio_setup(void);
void uart_setup(void);
void rtc_setup(void);
void IRQ_Handler(void);
void rtc_irq_handler(void);

int main(void){
	char horas[100], minutos[100], segundos[100];

	gpio_setup();
	uart_setup();
	i2c_setup();
	disable_wdt();

	putString("\nQue horas são: ");
	getString(horas, sizeof(horas));

	putString("\nMinutos: ");
	getString(minutos, sizeof(minutos));

	putString("\nSegundos: ");
	getString(segundos, sizeof(segundos));

	putString("\nProjeto Final de TPSE I\n");

	rtc_setup();
	define_hour(horas);
	define_minute(minutos);
	define_second(segundos);

	while(1);
	return 0;
}

// As funções
void int_to_str(short int f,char *c){
    short int valor = f;
	short int aux, i = 0, j, start;
	char swap;

	if(valor == 0){
		c[i++] = '0';
		c[i] = '\0';
	}
	if(valor < 0){
		c[i++] = '-';
		valor = -valor;
	}

	start = i;
	while(valor > 0){
		aux = valor % 10;
		c[i++] = aux + '0';
		valor = valor / 10;
	}
	for(j = 0; j < (i - start)/2; j++){
		swap = c[start + j];
		c[start + j] = c[i - 1 - j];
		c[i - 1 - j] = swap;
	}

	c[i] = '\0';
}

void delay(int limite){
	int i;
	for(i = 0; i < limite; i++);
}

void led_on(int i){
	int aux;
	aux = i;
	gpio1_setdataout(aux);
}

void led_off(int i){
	int aux;
	aux = i;
	gpio1_cleardataout(aux);
}

void print_time(void){
  	unsigned char h,m,s;
	char temperatura[10];

  	h = HOURS_REG;
  	m = MINUTES_REG;
  	s = SECONDS_REG;
  	putString("Hora: ");
  	//converte de BCD para ascii
  	//hora
  	putCh(0x30 + ((h >> 4) & 0x3)); //dezena
  	putCh(0x30 + ((h >> 0) & 0xf)); //unidade
  	putCh(':');
  	//minutos
  	putCh(0x30 + ((m >> 4) & 0x7)); //dezena
  	putCh(0x30 + ((m >> 0) & 0xf)); //unidade
   	putCh(':');
  	//segundos
  	putCh(0x30 + ((s >> 4) & 0x7)); //dezena
  	putCh(0x30 + ((s >> 0) & 0xf)); //unidade

	// temperatura
	temp = i2c_read_sensor();
	int_to_str(temp,temperatura);
	putString(" Temperatura: ");
	putString(temperatura);
	putString("°C");
	
	if(temp > max){
		max = temp;
	}
	int_to_str(max,temperatura);
	putString(" Temperatura Máxima: ");
	putString(temperatura);
	putString("°C");

	if(temp < min){
		min = temp;
	}
	int_to_str(min,temperatura);
	putString(" Temperatura Mínima: ");
	putString(temperatura);
	putString("°C");

  	putCh('\r');
	i2c_module_config();
}

void i2c_setup(void){
	i2c1_clock_enable();
	i2c1_pin_mux();
	i2c_module_config();
}

void gpio_setup(void){
	gpio1_clock_enable();
	gpio1_output_enable(21);
	gpio1_output_enable(22);
}

void uart_setup(void){
	uart0_clock_enable();
	uart0_pin_mux();
	uart0_config();
}

void rtc_setup(void){
	rtc_clock_enable();
	rtc_write_protection_disable();
	rtc_external_clock();
	rtc_interrupt_enable();
	start_rtc();
	intc_interrupt_rtc_accept();
}

void rtc_irq_handler(void){
	// Pisca o led
	((led_status_1) ? led_on(21) : led_off(21));
	((led_status_1) ? (led_status_1 = false) : (led_status_1 = true));

	// Imprime a hora
	print_time();
	if(temp >= TARGET_TEMP){
		led_on(22);
		led_status_2 = true;
	}
	else{
		led_off(22);
		led_status_2 = false;
	}
}

void IRQ_Handler(void){
	unsigned int irq_number = (INTC_SIR_IRQ & 0x7f);
	if(irq_number == 75){
		rtc_irq_handler();
	}
	/* Reconhece a IRQ */
	INTC_CONTROL = 0x1;
}
