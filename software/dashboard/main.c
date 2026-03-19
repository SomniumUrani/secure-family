#include <raylib.h>
#include <stdlib.h>
#include <stdio.h>
#include <poll.h>
#include <fcntl.h>

#include "utils.h"
#include "data.h"
#include "graphics.h"

int main(){
	int serialfd = open("/dev/ttyUSB0", O_RDONLY);
	if (serialfd < 0) return 1;

	int t = 0;

	struct data_t data;
	struct pollfd pollinPPG;


	InitWindow(800, 800, "x");

	while (!WindowShouldClose()) {
		t++;
		updateSerial(serialfd, &data, &pollinPPG);
		updateGraphics(data, t);

		if (t > 400) t = 0;
	}


	CloseWindow();
	return 0;
}

