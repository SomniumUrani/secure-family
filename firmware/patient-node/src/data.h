#pragma once
#include <stdint.h>

struct ppgData_s{
	uint32_t red;
	uint32_t ired;
	uint32_t processedHR;
};


void readPPG();
void processPPG();
