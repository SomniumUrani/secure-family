#include <stdint.h>
#include <stdlib.h>

#include "utils.h"

int token2int(char * line, uint64_t offset){
	char token[9];
	for (int i = 0; i < 8; i++){
		token[i] = line[offset + i];
	}
	token[8] = 0;

	return (int) strtol(token, NULL, 16);
}
