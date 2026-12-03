#include "menu.h"

static const int pressBeats[] = {4, 8};
static const int pressBeatCount = (int)(sizeof pressBeats / sizeof pressBeats[0]);

static int heardBeat = -1;
static int lastResult = RHYTHM_IDLE;

static RhythmState state = {
    .result = RHYTHM_IDLE,
    .resultTimer = 0,
    .waitingBeat = -1,
    .judgedBeat = -1
};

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
    const char *title = "Rythm Yeen";
    const char *subtitle = "vs Doggies";
    const char *quit = "Quit";
    int titleSize = 64;
    int subtitleSize = 32;
    int quitSize = 32;
    int titleX = (GetScreenWidth() - MeasureText(title, titleSize)) / 2;
    int subtitleX = (GetScreenWidth() - MeasureText(subtitle, subtitleSize)) / 2;
    int titleY = GetScreenHeight() / 6;
    int quitWidth = MeasureText(quit, quitSize);

    ClearBackground(BLUE);
    DrawText(title, titleX, titleY, titleSize, RAYWHITE);
    DrawText(subtitle, subtitleX, titleY + 80, subtitleSize, RAYWHITE);
    DrawRectangleRounded(button, 0.5f, 12, hover ? ORANGE : DARKBLUE);
    DrawText(quit, (int)(button.x + (button.width - quitWidth) / 2.0f),
             (int)(button.y + (button.height - quitSize) / 2.0f), quitSize, RAYWHITE);
}

void DrawCoffeeTutorial(const Conductor cond, Music music) {
    ClearBackground(DARKBLUE);
    DrawText("Café da manhã", 10, 10, 40, RAYWHITE);
    DrawText("As hienas não podem começar o dia sem um", 10, 60, 30, RAYWHITE);
    DrawText("café feito pela unica maquina de café, você!", 10, 100, 30, RAYWHITE);
    DrawText("Aperte Z na quarta batida para encher os copos", 10, 160, 30, RAYWHITE);
    DrawText("de café", 10, 200, 30, RAYWHITE);

    bool onTime = RhythmInWindow(&cond, pressBeats, pressBeatCount);
    Color circle = BLUE;
    Color letter = RAYWHITE;
    const char *judge = "";

    for (int step = 0; step < 3; step++) {
        bool isTell = RhythmTellLit(&cond, pressBeats, pressBeatCount, 3 - step);
        DrawCircle(280 + step * 80, 500, 30, isTell ? ORANGE : BLUE);
    }

    if (state.result == RHYTHM_HIT) {
        circle = YELLOW;
        letter = BLACK;
    } else if (state.result == RHYTHM_OFFBEAT || state.result == RHYTHM_MISS) {
        circle = RED;
    } else if (onTime) {
        circle = ORANGE;
        letter = BLACK;
    }

    DrawCircle(520, 500, 30, circle);
    DrawText("Z", 520 - MeasureText("Z", 20) / 2, 500, 20, letter);

    if (state.result == RHYTHM_HIT || state.result == RHYTHM_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (state.result == RHYTHM_MISS)
        judge = "miss";

    if (judge[0] != '\0')
        DrawText(judge, 550 - MeasureText(judge, 20) / 2, 460, 20, BLACK);
}

void UpdateTutorial(Conductor *cond, float dt, Sound fxCoffeeHint, Sound fxQuickPour) {
    RhythmUpdate(&state, cond, pressBeats, pressBeatCount, dt);
    SetSoundVolume(fxCoffeeHint, 1.6f);
    SetSoundVolume(fxQuickPour, 3.0f);

    if (cond->beat != heardBeat) {
        heardBeat = cond->beat;
        if (RhythmTellLit(cond, pressBeats, pressBeatCount, 2))
            PlaySound(fxCoffeeHint);
    }
    if (state.result == RHYTHM_HIT && lastResult != RHYTHM_HIT)
        PlaySound(fxQuickPour);
        lastResult = state.result;
    if (state.result == RHYTHM_IDLE && lastResult != RHYTHM_IDLE) {
        lastResult = state.result;
    }
}

MenuAction UpdateMenu(void) {
    if (CheckCollisionPointRec(GetMousePosition(), QuitButton()) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return MENU_QUIT;
    return MENU_NONE;
}
