// player.c
#include "structures.h"

void DrawMenu() {
    ClearBackground(BLUE);

    const char *title = "Rythm Yeen";
    const char *subtitle = "vs Doggies";
    int titleSize = 64;
    int subtitleSize = 32;
    int titleX = (GetScreenWidth() - MeasureText(title, titleSize)) / 2;
    int subtitleX = (GetScreenWidth() - MeasureText(subtitle, subtitleSize)) / 2;
    int titleY = GetScreenHeight() / 6;

    DrawText(title, titleX, titleY, titleSize, RAYWHITE);
    DrawText(subtitle, subtitleX, titleY + 80, subtitleSize, RAYWHITE);
}
