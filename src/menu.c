#include "menu.h"

static const int pressBeats[] = {4, 8};
static const int pressBeatCount = (int)(sizeof pressBeats / sizeof pressBeats[0]);

static int PourTime = 0;

static RhythmState state = {
    .result = RHYTHM_IDLE,
    .resultTimer = 0,
    .waitingBeat = -1,
    .judgedBeat = -1};

static Rectangle QuitButton(void)
{
    Rectangle button = {0};
    button.width = 220.0f;
    button.height = 64.0f;
    button.x = (GetScreenWidth() - button.width) / 2.0f;
    button.y = GetScreenHeight() * 0.72f;
    return button;
}

void DrawMenu(void)
{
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

void DrawCoffeeTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[])
{
    ClearBackground(DARKBLUE);
    DrawText("Café da manhã", 10, 10, 40, RAYWHITE);
    DrawText("As hienas não podem começar o dia sem um", 10, 60, 30, RAYWHITE);
    DrawText("café feito pela unica maquina de café, você!", 10, 100, 30, RAYWHITE);
    DrawText("Aperte Z na quarta batida para encher os copos", 10, 160, 30, RAYWHITE);
    DrawText("de café", 10, 200, 30, RAYWHITE);

    ClearBackground(GRAY);

    bool onTime = RhythmInWindow(&cond, pressBeats, pressBeatCount);
    Color circle = BLUE;
    Color letter = RAYWHITE;
    const char *judge = "";

    for (int step = 0; step < 3; step++)
    {
        bool isTell = RhythmTellLit(&cond, pressBeats, pressBeatCount, 3 - step);
        DrawCircle(230 + step * 80, 450, 30, isTell ? ORANGE : BLUE);
    }

    if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 3) && passUp == 1)
    {
        InitDrawings(drawings, (Vector2){345.0f, 520.0f}, 3, texture[2], 3.0f);
        passUp = 0;
    }
    if (!RhythmTellLit(&cond, pressBeats, pressBeatCount, 3))
        passUp = 1;

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[2].id)
        {
            drawings[i].position.x += 3;
            if (drawings[i].position.x > (GetScreenWidth() + 50.0f))
                drawings[i].active = false;
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 0) && drawings[i].position.x > 550 && drawings[i].position.x < 750)
            {
                if (state.result == RHYTHM_HIT)
                    drawings[i].currentFrame = 1;
                if (state.result == RHYTHM_OFFBEAT)
                    drawings[i].currentFrame = 2;
            }
        }
        if (drawings[i].texture.id == texture[1].id)
        {
            drawings[i].frameCounter += GetFrameTime();
            if (drawings[i].frameCounter >= 0.02f)
            {
                drawings[i].currentFrame = (drawings[i].currentFrame + 1) % drawings[i].frames;
                drawings[i].frameCounter = 0;
            }
        }
        if (drawings[i].texture.id == texture[0].id)
        {
            if (PourTime <= 0)
                drawings[i].currentFrame = 0;
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 1))
            {
                drawings[i].currentFrame = 1;
            }
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 0))
            {
                drawings[i].currentFrame = 2;
                DrawLineEx((Vector2){650.0f, 440.0f}, (Vector2){650.0f, 505.0f}, 3, BROWN);
            }
        }
    }

    if (state.result == RHYTHM_HIT)
    {
        circle = YELLOW;
        letter = BLACK;
    }
    else if (state.result == RHYTHM_OFFBEAT || state.result == RHYTHM_MISS)
    {
        circle = RED;
    }
    else if (onTime)
    {
        circle = ORANGE;
        letter = BLACK;
    }

    DrawCircle(470, 450, 30, circle);
    DrawText("Z", 470 - MeasureText("Z", 20) / 2, 450, 20, letter);

    if (state.result == RHYTHM_HIT || state.result == RHYTHM_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (state.result == RHYTHM_MISS)
        judge = "miss";

    if (judge[0] != '\0')
        DrawText(judge, 500 - MeasureText(judge, 20) / 2, 410, 20, BLACK);
}

void DrawWorkTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[])
{
    ClearBackground(DARKBLUE);
    DrawText("Café da manhã", 10, 10, 40, RAYWHITE);
    DrawText("As hienas não podem começar o dia sem um", 10, 60, 30, RAYWHITE);
    DrawText("café feito pela unica maquina de café, você!", 10, 100, 30, RAYWHITE);
    DrawText("Aperte Z na quarta batida para encher os copos", 10, 160, 30, RAYWHITE);
    DrawText("de café", 10, 200, 30, RAYWHITE);

    ClearBackground(GRAY);

    bool onTime = RhythmInWindow(&cond, pressBeats, pressBeatCount);
    Color circle = BLUE;
    Color letter = RAYWHITE;
    const char *judge = "";

    for (int step = 0; step < 3; step++)
    {
        bool isTell = RhythmTellLit(&cond, pressBeats, pressBeatCount, 3 - step);
        DrawCircle(230 + step * 80, 450, 30, isTell ? ORANGE : BLUE);
    }

    if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 3) && passUp == 1)
    {
        InitDrawings(drawings, (Vector2){345.0f, 520.0f}, 3, texture[2], 3.0f);
        passUp = 0;
    }
    if (!RhythmTellLit(&cond, pressBeats, pressBeatCount, 3))
        passUp = 1;

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[2].id)
        {
            drawings[i].position.x += 3;
            if (drawings[i].position.x > (GetScreenWidth() + 50.0f))
                drawings[i].active = false;
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 0) && drawings[i].position.x > 550 && drawings[i].position.x < 750)
            {
                if (state.result == RHYTHM_HIT)
                    drawings[i].currentFrame = 1;
                if (state.result == RHYTHM_OFFBEAT)
                    drawings[i].currentFrame = 2;
            }
        }
        if (drawings[i].texture.id == texture[1].id)
        {
            drawings[i].frameCounter += GetFrameTime();
            if (drawings[i].frameCounter >= 0.02f)
            {
                drawings[i].currentFrame = (drawings[i].currentFrame + 1) % drawings[i].frames;
                drawings[i].frameCounter = 0;
            }
        }
        if (drawings[i].texture.id == texture[0].id)
        {
            if (PourTime <= 0)
                drawings[i].currentFrame = 0;
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 1))
            {
                drawings[i].currentFrame = 1;
            }
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 0))
            {
                drawings[i].currentFrame = 2;
                DrawLineEx((Vector2){650.0f, 440.0f}, (Vector2){650.0f, 505.0f}, 3, BROWN);
            }
        }
    }

    if (state.result == RHYTHM_HIT)
    {
        circle = YELLOW;
        letter = BLACK;
    }
    else if (state.result == RHYTHM_OFFBEAT || state.result == RHYTHM_MISS)
    {
        circle = RED;
    }
    else if (onTime)
    {
        circle = ORANGE;
        letter = BLACK;
    }

    DrawCircle(470, 450, 30, circle);
    DrawText("Z", 470 - MeasureText("Z", 20) / 2, 450, 20, letter);

    if (state.result == RHYTHM_HIT || state.result == RHYTHM_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (state.result == RHYTHM_MISS)
        judge = "miss";

    if (judge[0] != '\0')
        DrawText(judge, 500 - MeasureText(judge, 20) / 2, 410, 20, BLACK);
}

void DrawSpyTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[])
{
    ClearBackground(DARKBLUE);
    DrawText("Café da manhã", 10, 10, 40, RAYWHITE);
    DrawText("As hienas não podem começar o dia sem um", 10, 60, 30, RAYWHITE);
    DrawText("café feito pela unica maquina de café, você!", 10, 100, 30, RAYWHITE);
    DrawText("Aperte Z na quarta batida para encher os copos", 10, 160, 30, RAYWHITE);
    DrawText("de café", 10, 200, 30, RAYWHITE);

    ClearBackground(GRAY);

    bool onTime = RhythmInWindow(&cond, pressBeats, pressBeatCount);
    Color circle = BLUE;
    Color letter = RAYWHITE;
    const char *judge = "";

    for (int step = 0; step < 3; step++)
    {
        bool isTell = RhythmTellLit(&cond, pressBeats, pressBeatCount, 3 - step);
        DrawCircle(230 + step * 80, 450, 30, isTell ? ORANGE : BLUE);
    }

    if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 3) && passUp == 1)
    {
        InitDrawings(drawings, (Vector2){345.0f, 520.0f}, 3, texture[2], 3.0f);
        passUp = 0;
    }
    if (!RhythmTellLit(&cond, pressBeats, pressBeatCount, 3))
        passUp = 1;

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[2].id)
        {
            drawings[i].position.x += 3;
            if (drawings[i].position.x > (GetScreenWidth() + 50.0f))
                drawings[i].active = false;
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 0) && drawings[i].position.x > 550 && drawings[i].position.x < 750)
            {
                if (state.result == RHYTHM_HIT)
                    drawings[i].currentFrame = 1;
                if (state.result == RHYTHM_OFFBEAT)
                    drawings[i].currentFrame = 2;
            }
        }
        if (drawings[i].texture.id == texture[1].id)
        {
            drawings[i].frameCounter += GetFrameTime();
            if (drawings[i].frameCounter >= 0.02f)
            {
                drawings[i].currentFrame = (drawings[i].currentFrame + 1) % drawings[i].frames;
                drawings[i].frameCounter = 0;
            }
        }
        if (drawings[i].texture.id == texture[0].id)
        {
            if (PourTime <= 0)
                drawings[i].currentFrame = 0;
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 1))
            {
                drawings[i].currentFrame = 1;
            }
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 0))
            {
                drawings[i].currentFrame = 2;
                DrawLineEx((Vector2){650.0f, 440.0f}, (Vector2){650.0f, 505.0f}, 3, BROWN);
            }
        }
    }

    if (state.result == RHYTHM_HIT)
    {
        circle = YELLOW;
        letter = BLACK;
    }
    else if (state.result == RHYTHM_OFFBEAT || state.result == RHYTHM_MISS)
    {
        circle = RED;
    }
    else if (onTime)
    {
        circle = ORANGE;
        letter = BLACK;
    }

    DrawCircle(470, 450, 30, circle);
    DrawText("Z", 470 - MeasureText("Z", 20) / 2, 450, 20, letter);

    if (state.result == RHYTHM_HIT || state.result == RHYTHM_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (state.result == RHYTHM_MISS)
        judge = "miss";

    if (judge[0] != '\0')
        DrawText(judge, 500 - MeasureText(judge, 20) / 2, 410, 20, BLACK);
}

MenuAction UpdateMenu(void)
{
    if (CheckCollisionPointRec(GetMousePosition(), QuitButton()) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return MENU_QUIT;
    return MENU_NONE;
}
