#include <raylib.h>
#include "data.h"
#include "graphics.h"

void updateGraphics(struct data_t data, int t){
	BeginDrawing();
	ClearBackground(BLACK);

	DrawCircle(t, data.ppg_ir , 10, RED);

	EndDrawing();	
}
