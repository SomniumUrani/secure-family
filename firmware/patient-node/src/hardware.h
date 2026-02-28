#pragma once
#include <stdint.h>
#include "utils.h"

#define PPG_ADDR 0x57
#define PPG_READ_REG 0x07

#define PPG_CONFIG_TABLE_COUNT 7
#define PPG_CONFIG_TABLE_COL   2
static itc_command ppgConfigTable[] = {
	{ .address = 0x09, .value = 0b011},
	{ .address = 0x0A, .value = 0x27},
	{ .address = 0x0C, .value = 0x24},
	{ .address = 0x0D, .value = 0x24},
	{ .address = 0x04, .value = 0x00},
	{ .address = 0x05, .value = 0x00},
	{ .address = 0x06, .value = 0x00}
};
