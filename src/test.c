// player.c
#include "structures.h"

void UpdateTest(float *inputTimer, float dt, Conductor cond, int *response) {
    if (*inputTimer > 0)
        *inputTimer -= dt;

    if (IsKeyPressed(KEY_H)) {
        if (IsCursorHidden())
            ShowCursor();
        else
            HideCursor();
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (cond.beat % 8 == 7) {
            *response = 1;
            *inputTimer = cond.crotchet * 2;
        } else {
            *response = 2;
            *inputTimer = cond.crotchet;
        }
    }
    if (cond.beat % 8 == 0 && *response != 1) {
        *response = 2;
        *inputTimer = cond.crotchet;
    }
    if (*inputTimer < 0) {
        *inputTimer = 0;
        *response = 0;
    }
}

void DrawTest(const Conductor cond, Music music, float inputTimer, float percentPlayed, int response) {
    // Setup the back buffer for drawing (clear color and depth buffers)
    ClearBackground(BLUE);

    // debug
    DrawText(TextFormat("test\ncrochet: %.2f\nlength: %.2f\nplayed: "
                        "%.2f\nbeat: %d\ninput: %.2f",
                        cond.crotchet, GetMusicTimeLength(music),
                        GetMusicTimePlayed(music), cond.beat, inputTimer),
                10, 10, 15, BLACK);

    // show time
    DrawText(TextFormat("%02.0f:%02d", GetMusicTimePlayed(music) / 60,
                        (int)GetMusicTimePlayed(music) % 60),
                650, 100, 20, BLACK);

    // playtime
    DrawRectangle(200, 100, 400, 12, LIGHTGRAY);
    DrawRectangle(200, 100, (int)(percentPlayed * 400.0f), 12, MAROON);

    // draw circles
    for (int i = 1; i < 4; i++) {
        if (cond.beat % 8 == i * 2 || cond.beat % 8 == i * 2 - 1)
            DrawCircle(150 + (i * 100), 400, 40, ORANGE);
        else
            DrawCircle(150 + (i * 100), 400, 40, DARKBLUE);
    }
    switch (response) {
    case 0:
        DrawCircle(550, 400, 40, DARKBLUE);
        break;
    case 1:
        DrawCircle(550, 400, 40, YELLOW);
        break;
    case 2:
        DrawCircle(550, 400, 40, RED);
        break;
    }
}