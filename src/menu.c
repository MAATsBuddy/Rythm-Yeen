// player.c
#include "structures.h"

void DrawMenu() {
    ClearBackground(BLUE);
    
    Vector2 pos = {100.0f, 200.0f};
    DrawCircleV(pos, 25.0f, GREEN);
    DrawText("This is not a button", 100, 200, 20, BLACK);
}