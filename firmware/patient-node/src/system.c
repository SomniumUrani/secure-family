#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/stm32/exti.h>
#include <libopencm3/stm32/f4/nvic.h>
#include <libopencm3/stm32/i2c.h>
#include <libopencm3/cm3/nvic.h>
#include <libopencm3/cm3/systick.h>

#include "system.h"

void systemInit(void){
	rcc_periph_clock_enable(RCC_GPIOA);
	rcc_periph_clock_enable(RCC_GPIOB);
	rcc_periph_clock_enable(RCC_GPIOC);
	rcc_periph_clock_enable(RCC_USART2);
	rcc_periph_clock_enable(RCC_I2C1);
	rcc_periph_clock_enable(RCC_SYSCFG);

	gpio_mode_setup(GPIO_PORT_C_BASE, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO13);

	//PPG Interrupt (PB0)
	gpio_mode_setup(GPIO_PORT_B_BASE, GPIO_MODE_INPUT, GPIO_PUPD_NONE, GPIO0);
	exti_select_source(EXTI0, GPIOB);
	exti_set_trigger(EXTI0, EXTI_TRIGGER_FALLING);
	exti_enable_request(EXTI0);
	nvic_enable_irq(NVIC_EXTI0_IRQ);

	//PPG I2C (PB6-7)
	gpio_mode_setup(GPIO_PORT_B_BASE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO6 | GPIO7);
	gpio_set_af(GPIO_PORT_B_BASE, GPIO_AF4, GPIO6 | GPIO7);
	gpio_set_output_options(GPIOB, GPIO_OTYPE_OD, GPIO_OSPEED_50MHZ, GPIO6 | GPIO7);

	i2c_peripheral_disable(I2C1);
	i2c_set_clock_frequency(I2C1, 42);
	i2c_set_speed(I2C1, i2c_speed_sm_100k, 42);
	i2c_peripheral_enable(I2C1);

	//UART (PA2-3)
	gpio_mode_setup(GPIO_PORT_A_BASE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO2 | GPIO3);
	gpio_set_af(GPIO_PORT_A_BASE, GPIO_AF7, GPIO2 | GPIO3);

	usart_set_baudrate(USART2, 115200);
    usart_set_databits(USART2, 8);
    usart_set_stopbits(USART2, USART_STOPBITS_1);
    usart_set_mode(USART2, USART_MODE_TX_RX);
    usart_set_parity(USART2, USART_PARITY_NONE);
    usart_set_flow_control(USART2, USART_FLOWCONTROL_NONE);

	usart_enable(USART2);

	systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
    systick_set_reload(rcc_ahb_frequency / 1000 - 1);
    systick_interrupt_enable();
    systick_counter_enable();
}

extern volatile uint32_t system_millis;
void sys_tick_handler(void) {
    system_millis++;
}
