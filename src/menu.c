#include "menu.h"

static const int pressBeatsCo[] = {4, 8};
static const int pressBeatCountCo = (int)(sizeof pressBeatsCo / sizeof pressBeatsCo[0]);
static const int pressBeatsWo[] = {3, 5, 7, 9, 11, 13, 14, 15};
static const int pressBeatCountWo = (int)(sizeof pressBeatsWo / sizeof pressBeatsWo[0]);
static const int pressBeatsSp[] = {9, 11, 13, 14};
static const int pressBeatCountSp = (int)(sizeof pressBeatsSp / sizeof pressBeatsSp[0]);

static int PourTime = 0;
static bool Triple = false;
static bool Barks[8] = {true, false, false, false, false, false, false, false};
static bool Hips[8] = {false, false, false, false, false, false, false, false};


static RhythmState state = {
    .result = RHYTHM_IDLE,
    .resultTimer = 0,
    .waitingBeat = -1,
    .judgedBeat = -1};

static Rectangle MenuButton(int index)
{
    Rectangle button = {0};
    button.width = 340.0f;
    button.height = 64.0f;
    button.x = (GetScreenWidth() - button.width) / 2.0f;
    button.y = GetScreenHeight() * 0.40f + index * (button.height + 14.0f);
    return button;
}

static void DrawMenuButton(Rectangle button, const char *label, bool hover)
{
    int size = 32;
    int width = MeasureText(label, size);
    DrawRectangleRounded(button, 0.5f, 12, hover ? ORANGE : DARKBLUE);
    DrawText(label, (int)(button.x + (button.width - width) / 2.0f),
             (int)(button.y + (button.height - size) / 2.0f), size, RAYWHITE);
}

static void DrawContinueHint(void)
{
    const char *hint = "Aperte Enter para continuar...";
    DrawText(hint, 480, 575, 20, YELLOW);
}

void DrawMenu(void)
{
    Vector2 mouse = GetMousePosition();
    const char *labels[] = {"Café", "Trabalho", "Espião", "Quit"};
    const char *title = "Rythm Yeen";
    const char *subtitle = "vs Doggies";
    int titleSize = 64;
    int subtitleSize = 32;
    int titleX = (GetScreenWidth() - MeasureText(title, titleSize)) / 2;
    int subtitleX = (GetScreenWidth() - MeasureText(subtitle, subtitleSize)) / 2;
    int titleY = GetScreenHeight() / 6;

    ClearBackground(BLUE);
    DrawText(title, titleX, titleY, titleSize, RAYWHITE);
    DrawText(subtitle, subtitleX, titleY + 80, subtitleSize, RAYWHITE);
    for (int i = 0; i < 4; i++)
    {
        Rectangle button = MenuButton(i);
        DrawMenuButton(button, labels[i], CheckCollisionPointRec(mouse, button));
    }
}

void DrawCoffeeTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[])
{
    ClearBackground(GRAY);
    DrawText("Café da manhã", 10, 10, 40, RAYWHITE);
    DrawText("As hienas não podem começar o dia sem um", 10, 60, 30, RAYWHITE);
    DrawText("café feito pela unica maquina de café, você!", 10, 100, 30, RAYWHITE);
    DrawText("Aperte Z na quarta batida para encher os copos", 10, 140, 30, RAYWHITE);
    DrawText("de café", 10, 180, 30, RAYWHITE);
    DrawText("- Wulf, sua assistente", 10, 220, 20, RAYWHITE);
    DrawContinueHint();

    bool onTime = RhythmInWindow(&cond, pressBeatsCo, pressBeatCountCo);
    Color letter = RAYWHITE;
    const char *judge = "";

    for (int step = 0; step < 4; step++)
    {
        bool isTell = RhythmTellLit(&cond, pressBeatsCo, pressBeatCountCo, 3 - step);
        DrawCircle(330 + step * 80, 450, 30, isTell ? ORANGE : BLUE);
    }

    if (RhythmTellLit(&cond, pressBeatsCo, pressBeatCountCo, 3) && cond.passUp)
    {
        InitDrawings(drawings, (Vector2){345.0f, 520.0f}, 3, texture[2], 3.0f);
    }
    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[2].id)
        {
            drawings[i].position.x += 3;
            if (drawings[i].position.x > (GetScreenWidth() + 50.0f))
                drawings[i].active = false;
            if (RhythmTellLit(&cond, pressBeatsCo, pressBeatCountCo, 0) && drawings[i].position.x > 550 && drawings[i].position.x < 750)
            {
                drawings[i].currentFrame = 1;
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
            if (RhythmTellLit(&cond, pressBeatsCo, pressBeatCountCo, 1))
            {
                drawings[i].currentFrame = 1;
            }
            if (RhythmTellLit(&cond, pressBeatsCo, pressBeatCountCo, 0) && cond.passUp)
                drawings[i].frameCounter = 0.12f;
            if (drawings[i].frameCounter > 0)
            {
                drawings[i].currentFrame = 2;
                DrawLineEx((Vector2){650.0f, 440.0f}, (Vector2){650.0f, 505.0f}, 3, BROWN);
                drawings[i].frameCounter -= GetFrameTime();
            }
        }
    }

    DrawText("Z", 570 - MeasureText("Z", 20) / 2, 440, 20, letter);

    if (state.result == RHYTHM_HIT || state.result == RHYTHM_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (state.result == RHYTHM_MISS)
        judge = "miss";

    if (judge[0] != '\0')
        DrawText(judge, 500 - MeasureText(judge, 20) / 2, 410, 20, BLACK);
}

void DrawWorkTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[])
{
    ClearBackground(GRAY);
    DrawText("Trabalho", 10, 10, 40, RAYWHITE);
    DrawText("Hora de treinar! Acompanhe o ritmo do general.", 10, 60, 30, RAYWHITE);
    DrawText("Quando ouvir 3 batidas rapidas, aperte Z nas", 10, 100, 30, RAYWHITE);
    DrawText("Três batidas, ao invez de uma sim e uma não", 10, 140, 30, RAYWHITE);
    DrawText("- Wulf, sua assistente", 10, 180, 20, RAYWHITE);
    DrawContinueHint();

    bool onTime = RhythmInWindow(&cond, pressBeatsWo, pressBeatCountWo);
    const char *judge = "";

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[6].id)
        {
            drawings[i].currentFrame = 0;
            if (cond.passUp && RhythmTellLit(&cond, pressBeatsWo, pressBeatCountWo, 1) && !RhythmTellLit(&cond, pressBeatsWo, pressBeatCountWo, 2) && !RhythmTellLit(&cond, pressBeatsWo, pressBeatCountWo, 0))
                drawings[i].frameCounter = 0.33f;
            if (cond.passUp && RhythmTellLit(&cond, pressBeatsWo, pressBeatCountWo, 2) && RhythmTellLit(&cond, pressBeatsWo, pressBeatCountWo, 3) && RhythmTellLit(&cond, pressBeatsWo, pressBeatCountWo, 4))
            {
                    drawings[i].frameCounter = 0.46f;
                    Triple = true;
            }
            if (drawings[i].frameCounter > 0.0f)
            {
                if(Triple)
                {
                    if(drawings[i].frameCounter > 0.33f)
                        drawings[i].currentFrame = 1;
                    else if(drawings[i].frameCounter > 0.16f)
                        drawings[i].currentFrame = 2;
                    else
                        drawings[i].currentFrame = 3;
                }
                else
                    drawings[i].currentFrame = 1;
                drawings[i].frameCounter -= GetFrameTime();
            }
            else
                Triple = false;
        }
        if (drawings[i].texture.id == texture[14].id)
        {
            drawings[i].currentFrame = 0;
            if (RhythmTellLit(&cond, pressBeatsWo, pressBeatCountWo, 0) && cond.passUp)
                drawings[i].frameCounter = 0.4f;
            if (drawings[i].frameCounter > 0.0f)
            {
                drawings[i].currentFrame = 3;
                drawings[i].frameCounter -= GetFrameTime();
            }
            if (drawings[i].frameCounter > 0.1f)
                drawings[i].currentFrame = 2;
            if (drawings[i].frameCounter > 0.35f)
                drawings[i].currentFrame = 1;
        }
    }
}

void DrawSpyTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[])
{
    ClearBackground(GRAY);

    DrawText("Explanar os planos", 10, 10, 40, RAYWHITE);
    DrawText("O ultimo passo antes da guerra, ajude o nosso", 10, 60, 30, RAYWHITE);
    DrawText("espião a passar as informações do plano dos", 10, 100, 30, RAYWHITE);
    DrawText("Cachorrinhos, ouça e repita!", 10, 140, 30, RAYWHITE);
    DrawText("- Wulf, sua assistente", 10, 180, 20, RAYWHITE);
    DrawContinueHint();

    bool onTime = RhythmInWindow(&cond, pressBeatsSp, pressBeatCountSp);
    const char *judge = "";

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[10].id)
        {
            if (cond.passUp)
            {
                drawings[i].frameCounter = 0.33;
            }
            if (drawings[i].frameCounter > 0)
                drawings[i].frameCounter -= GetFrameTime();
            drawings[i].position.y = 420 + (drawings[i].frameCounter * 30);
        }
        if (drawings[i].texture.id == texture[9].id)
        {
            drawings[i].currentFrame = 0;
            if (RhythmTellLit(&cond, pressBeatsSp, pressBeatCountSp, 8) && cond.passUp)
            {
                drawings[i].frameCounter = 0.2f;
                Barks[cond.beat % 8] = true;
            }
            if (drawings[i].frameCounter > 0)
            {
                drawings[i].currentFrame = drawings[i].frameCounter > 0.1f ? 1 : 2;
                drawings[i].frameCounter -= GetFrameTime();
            }

        }
        if (drawings[i].texture.id == texture[11].id)
        {
            drawings[i].currentFrame = 0;
            if (RhythmTellLit(&cond, pressBeatsSp, pressBeatCountSp, 0) && cond.passUp)
            {
                drawings[i].frameCounter = 0.2f;
                Hips[(state.result == RHYTHM_HIT && cond.inputDiff < 0) ? (cond.beat + 1) % 8 : cond.beat % 8] = true;
            }

            if (drawings[i].frameCounter > 0)
            {
                drawings[i].currentFrame = 1;
                drawings[i].position.y = 500 + (drawings[i].frameCounter * 30);
                drawings[i].frameCounter -= GetFrameTime();
            }
        }
    }

    for(int i = 0; i < 8; i++)
    {
        if(Barks[i])
        {
            DrawText("Bark", 320 + (i * 60), 220, 20, BLACK);
        }
        if(Hips[i])
        {
            DrawText("Hip", 320 + (i * 60), 240, 20, DARKGRAY);
        }
    }
    if((cond.beat) % 16 == 0)
    {
        for(int i = 0; i < 8; i++)
        {
            Barks[i] = false;
            Hips[i] = false;
        }
    }
}

void ResetTutorial(void)
{
    state = (RhythmState){
        .result = RHYTHM_IDLE,
        .resultTimer = 0,
        .waitingBeat = -1,
        .judgedBeat = -1};
    PourTime = 0;
    Triple = false;
    for (int i = 0; i < 8; i++)
    {
        Barks[i] = false;
        Hips[i] = false;
    }
    Barks[0] = true;
}

bool UpdateTutorial(Conductor *cond, float dt, Tutorial which)
{
    const int *beats = pressBeatsCo;
    int beatCount = pressBeatCountCo;
    if (which == TUTORIAL_WORK)
    {
        beats = pressBeatsWo;
        beatCount = pressBeatCountWo;
    }
    else if (which == TUTORIAL_SPY)
    {
        beats = pressBeatsSp;
        beatCount = pressBeatCountSp;
    }
    RhythmUpdate(&state, cond, beats, beatCount, dt);
    return IsKeyPressed(KEY_ENTER);
}

MenuAction UpdateMenu(void)
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return MENU_NONE;

    Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, MenuButton(0)))
        return MENU_COFFEE;
    if (CheckCollisionPointRec(mouse, MenuButton(1)))
        return MENU_WORK;
    if (CheckCollisionPointRec(mouse, MenuButton(2)))
        return MENU_SPY;
    if (CheckCollisionPointRec(mouse, MenuButton(3)))
        return MENU_QUIT;
    return MENU_NONE;
}
