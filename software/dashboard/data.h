#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>


struct data_t {
	int ppg_r;
	int ppg_ir;
};



void updateSerial(int serialf, struct data_t * data, struct pollfd * pollppg);
