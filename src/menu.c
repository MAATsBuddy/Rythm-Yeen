#include "menu.h"

static Rectangle QuitButton(void) {
    Rectangle button = {0};
    button.width = 220.0f;
    button.height = 64.0f;
    button.x = (GetScreenWidth() - button.width) / 2.0f;
    button.y = GetScreenHeight() * 0.72f;
    return button;
}

void DrawMenu(void) {
    Rectangle button = QuitButton();
    Vector2 mouse = GetMousePosition();
    bool hover = CheckCollisionPointRec(mouse, button);
    int titleSize = 64;
    int subtitleSize = 32;
    int quitSize = 32;
    int titleX = (GetScreenWidth() - MeasureText(title, titleSize)) / 2;
    int subtitleX = (GetScreenWidth() - MeasureText(subtitle, subtitleSize)) / 2;
    int titleY = GetScreenHeight() / 6;
    int quitWidth = MeasureText(quit, quitSize);

    ClearBackground(BLUE);
    DrawText("Rythm Yeen", titleX, titleY, titleSize, RAYWHITE);
    DrawText("vs Doggies", subtitleX, titleY + 80, subtitleSize, RAYWHITE);
    DrawRectangleRounded(button, 0.5f, 12, hover ? ORANGE : DARKBLUE);
    DrawText("Quit", (int)(button.x + (button.width - quitWidth) / 2.0f),
             (int)(button.y + (button.height - quitSize) / 2.0f), quitSize, RAYWHITE);
}

void DrawCoffeeTutorial(void) {
    ClearBackground(DARKBLUE);
    DrawText("Café da manhã", 10, 10, 20, RAYWHITE);
    DrawText(TextFormat("As hienas não podem começar o dia sem um café\nvindo da sua maquina de café favorita\nAprete Z na quarta batida transformar os grãos em café"), 10, 30, 20, RAYWHITE);
    

}

MenuAction UpdateMenu(void) {
    if (CheckCollisionPointRec(GetMousePosition(), QuitButton()) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return MENU_QUIT;
    return MENU_NONE;
}
