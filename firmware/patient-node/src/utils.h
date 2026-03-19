#pragma once
#include <stdint.h>

typedef union {
	struct{
	uint8_t address;
	uint8_t value;
	};
	uint8_t rawCmd[2];
} itc_command;

void stringUsart(char string[]);
char * byte2text(uint32_t hexByte);
char * u32dec(uint32_t num);
void itcRegisterConfigs(itc_command * table, uint32_t howmany, uint32_t bytes, uint8_t itcAdress, uint32_t i2c);
