#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/stm32/exti.h>
#include <libopencm3/stm32/i2c.h>

#include "utils.h"
#include "system.h"
#include "hardware.h"
#include "data.h"

int main(void) {
	systemInit();
	stringUsart("Hi ");

	uint8_t itcDataBuffer[255];
	itc_command ppg;
	struct ppgData_s ppgData;

	itcRegisterConfigs(
			ppgConfigTable, 
			PPG_CONFIG_TABLE_COUNT, 
			PPG_CONFIG_TABLE_COL, 
			PPG_ADDR, 
			I2C1);

	while (1){
		ppg.address = PPG_READ_REG;
		ppg.value = 0;
		i2c_transfer7(I2C1, PPG_ADDR, ppg.rawCmd, 1, itcDataBuffer, 6);


		ppgData.red = ((uint32_t)itcDataBuffer[0] << 16) | 
                        ((uint32_t)itcDataBuffer[1] << 8)  | 
                         (uint32_t)itcDataBuffer[2];
        ppgData.red &= 0x03FFFF;
        ppgData.ired = ((uint32_t)itcDataBuffer[3] << 16) | 
                              ((uint32_t)itcDataBuffer[4] << 8)  | 
                               (uint32_t)itcDataBuffer[5];
        ppgData.ired &= 0x03FFFF;

        stringUsart("R:");
        stringUsart(byte2text(ppgData.red));
        stringUsart(" IR:");
        stringUsart(byte2text(ppgData.ired));
        stringUsart("\r\n"); 

		for(volatile int i = 0; i < 500000; i++);
		gpio_toggle(GPIOC, GPIO13);
	}

	return 1;
}


