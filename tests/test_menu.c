#include "raylib.h"
#include "rlgl.h"
#include "structures.h"

#include <stdio.h>

static int g_failed = 0;

static void expect_true(const char *name, bool value) {
    if (!value) {
        fprintf(stderr, "FAIL %s\n", name);
        g_failed++;
    }
}

static void expect_color(const char *name, Color actual, Color expected) {
    if (actual.r != expected.r || actual.g != expected.g || actual.b != expected.b) {
        fprintf(stderr, "FAIL %s: got %d,%d,%d expected %d,%d,%d\n", name,
                actual.r, actual.g, actual.b, expected.r, expected.g, expected.b);
        g_failed++;
    }
}

static Image drawMenu(void) {
    Image screen;
    BeginDrawing();
    DrawMenu();
    rlDrawRenderBatchActive();
    screen = LoadImageFromScreen();
    EndDrawing();
    return screen;
}

static void test_quit_button_uses_the_note_colors(void) {
    float centerX = (GetScreenWidth() - 220.0f) / 2.0f + 110.0f;
    float centerY = GetScreenHeight() * 0.72f + 32.0f;
    Image idle;
    Image hover;
    Image away;

    SetMousePosition(0, 0);
    idle = drawMenu();
    expect_color("idle fill", GetImageColor(idle, (int)centerX, (int)centerY), DARKBLUE);
    expect_color("background stays blue", GetImageColor(idle, 10, 10), BLUE);
    UnloadImage(idle);

    SetMousePosition((int)centerX, (int)centerY);
    hover = drawMenu();
    expect_color("hover fill", GetImageColor(hover, (int)centerX, (int)centerY), ORANGE);
    expect_true("hover is not a click", UpdateMenu() == MENU_NONE);
    UnloadImage(hover);

    SetMousePosition(0, 0);
    away = drawMenu();
    expect_color("outside the button", GetImageColor(away, (int)centerX, (int)centerY), DARKBLUE);
    expect_true("outside is not a click", UpdateMenu() == MENU_NONE);
    UnloadImage(away);
}

static void test_quit_button_follows_the_window_size(void) {
    float centerX;
    float centerY;
    Image screen;

    SetWindowSize(1000, 700);
    centerX = (GetScreenWidth() - 220.0f) / 2.0f + 110.0f;
    centerY = GetScreenHeight() * 0.72f + 32.0f;
    SetMousePosition(0, 0);
    screen = drawMenu();
    expect_color("resized fill", GetImageColor(screen, (int)centerX, (int)centerY), DARKBLUE);
    expect_color("resized background", GetImageColor(screen, 10, 10), BLUE);
    UnloadImage(screen);
}

int main(void) {
    InitWindow(800, 600, "menu tests");

    test_quit_button_uses_the_note_colors();
    test_quit_button_follows_the_window_size();

    CloseWindow();

    if (g_failed != 0) {
        fprintf(stderr, "%d test(s) failed\n", g_failed);
        return 1;
    }

    printf("menu tests passed\n");
    return 0;
}
