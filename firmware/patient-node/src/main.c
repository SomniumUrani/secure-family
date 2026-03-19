#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/stm32/exti.h>
#include <libopencm3/stm32/i2c.h>

#include "utils.h"
#include "system.h"
#include "hardware.h"
#include "data.h"

itc_command ppg;
struct ppgData_s ppgData;
uint8_t itcDataBuffer[255];
volatile uint32_t system_millis = 0;

int main(void) {
	systemInit();
	stringUsart("Hi ");

	itcRegisterConfigs(
			ppgConfigTable,
			PPG_CONFIG_TABLE_COUNT,
			PPG_CONFIG_TABLE_COL,
			PPG_ADDR,
			I2C1);

	uint32_t last_time_sample = 0;
	while (1){
		if (system_millis - last_time_sample  < 10) goto skip;
		last_time_sample = system_millis;
		readPPG();
		processPPG();

        stringUsart(" IR:");
        stringUsart(u32dec(ppgData.ired));
        stringUsart(" HR:");
        stringUsart(u32dec(ppgData.processedHR));
        stringUsart("\r\n");

//		for(volatile int i = 0; i < 500000; i++);
		gpio_toggle(GPIOC, GPIO13);
		skip:
		__asm__("nop");
	}

	return 1;
}
