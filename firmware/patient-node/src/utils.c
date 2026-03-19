#include "utils.h"
#include "PINOUT_VARIANCE.h"

#include <libopencm3/stm32/usart.h>
#include <libopencm3/stm32/i2c.h>

void stringUsart(char string[]){
	while (*string){
		usart_send_blocking(DEBUG_USART, *string);
		string++;
	}
}

char * byte2text(uint32_t hexByte){

	uint8_t * bytes = (uint8_t *)&hexByte;
	uint8_t nibbles[8];
	static uint8_t output[9];

	for(
			int8_t ni = 0, bi = sizeof(uint32_t) - 1;
			bi >= 0; 
			ni = ni + 2, bi--
			){
		nibbles[ni] = bytes[bi] >> 4;
		nibbles[ni + 1] = bytes[bi] & 0x0F;
	}

	for (uint8_t i = 0; i < 8; i++){
		if (nibbles[i] <= 9){
			output[i] = nibbles[i] + 0x30;
		} else {
			output[i] = nibbles[i] + 0x37;
		}
	}
	output[8] = 0;
	return (char *) output;

}

void itcRegisterConfigs(itc_command * table, uint32_t howmany, uint32_t bytes, uint8_t itcAdress, uint32_t i2c){
	for (uint32_t i = 0; i < howmany; i++){
		i2c_transfer7(i2c, itcAdress, table[i].rawCmd , bytes, NULL, 0);
	}
}

char * u32dec(uint32_t num) {
    static char output[11]; 
    output[10] = '\0'; // Terminador de string al final
    int i = 9;

    if (num == 0) {
        output[i] = '0';
        return &output[i];
    }

    while (num > 0) {
        output[i] = (num % 10) + '0'; // Convertir el número a su carácter ASCII
        num /= 10;
        i--;
    }

    return &output[i + 1];
}
