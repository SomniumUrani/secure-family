#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <poll.h>
#include <unistd.h>

#include "data.h"
#include "utils.h"

void updateSerial(int serialf, struct data_t * data, struct pollfd * pollppg){
	char dataFrame[256];
	char c;
	int index = 0;
	pollppg->fd = serialf;
	pollppg->events = POLLIN;

	while (1) {
        poll(pollppg, 1, -1); 
        
        int n = read(serialf, &c, 1);
        if (n > 0) {
            if (c == '\n' || c == '\r') {
                if (index > 0) { 
                    break; 
                }
                continue;             }
            
            if (index < sizeof(dataFrame) - 1) {
                dataFrame[index++] = c;
            }
        }
    }

	dataFrame[index] = '\0'; 

    sscanf(dataFrame, "R:%x IR:%x", &data->ppg_r, &data->ppg_ir);
    printf("Dec: %i %i\n", data->ppg_r, data->ppg_ir);
    printf("Raw: %s\n\n", dataFrame);
}
