#include "game.h"

static const int pressBeatsCoffee[] = {
    12, 20, 24, 30, 34, 42, 46, 54, 58, 62, 66, 70, 72, 74, 76, 78, 80, 90, 94, 98, 102, 108, 110};
static const int pressBeatsWork[] = {
    2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40};
static const int pressBeatCountCoffee = (int)(sizeof pressBeatsCoffee / sizeof pressBeatsCoffee[0]);
static const int pressBeatCountWork = (int)(sizeof pressBeatsWork / sizeof pressBeatsWork[0]);

static int PourTime = 0;
static bool hasHint = false;

static RhythmState state = {
    .result = RHYTHM_IDLE,
    .resultTimer = 0,
    .waitingBeat = -1,
    .judgedBeat = -1};

void DrawCoffee(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[])
{
    ClearBackground(GRAY);

    bool onTime = RhythmInWindow(&cond, pressBeatsCoffee, pressBeatCountCoffee);
    const char *judge = "";

    DrawCircle(600, 80, 10, (cond.beat % 2) == 1 ? ORANGE : BLUE);
    DrawCircle(700, 80, 10, (cond.beat % 2) == 0 ? ORANGE : BLUE);

    if (RhythmTellLit(&cond, pressBeatsCoffee, pressBeatCountCoffee, 3) && passUp)
    {
        InitDrawings(drawings, (Vector2){70.0f, 300.0f}, 3, texture[2], 4.0f);
        passUp = 0;
    }
    if (!RhythmTellLit(&cond, pressBeatsCoffee, pressBeatCountCoffee, 3))
        passUp = 1;

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[2].id)
        {
            drawings[i].position.x += 8;
            if (drawings[i].position.x > (GetScreenWidth() + 50.0f))
                drawings[i].active = false;
            if (state.hitPulse && drawings[i].position.x > 500 && drawings[i].position.x < 800)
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
            if (drawings[i].frameCounter >= 0.008f)
            {
                drawings[i].currentFrame = (drawings[i].currentFrame + 1) % drawings[i].frames;
                drawings[i].frameCounter = 0;
            }
        }
        if (drawings[i].texture.id == texture[0].id)
        {
            if (PourTime <= 0)
                drawings[i].currentFrame = 0;
            if (RhythmTellLit(&cond, pressBeatsCoffee, pressBeatCountCoffee, 1) || RhythmTellLit(&cond, pressBeatsCoffee, pressBeatCountCoffee, 0))
            {
                drawings[i].currentFrame = 1;
            }
            if (PourTime > 0)
                drawings[i].currentFrame = 2;
        }
    }

    if (PourTime > 0)
    {
        PourTime -= 1;
        DrawLineEx((Vector2){650.0f, 200.0f}, (Vector2){650.0f, 305.0f}, 3, BROWN);
    }
}

void UpdateCoffee(Conductor *cond, float dt, Sound fxQuickPour, Sound fxCoffeeHint)
{
    RhythmUpdate(&state, cond, pressBeatsCoffee, pressBeatCountCoffee, dt);
    SetSoundVolume(fxCoffeeHint, 3.0f);
    SetSoundVolume(fxQuickPour, 2.0f);

    if (IsKeyPressed(KEY_Z))
    {
        PlaySound(fxQuickPour);
        PourTime = 3;
    }
    if (RhythmTellLit(cond, pressBeatsCoffee, pressBeatCountCoffee, 3) && passUp)
    {
        PlaySound(fxCoffeeHint);
    }
}

// _________________________________________________________________ WORK _____________________________________________________

void DrawWork(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[])
{
    ClearBackground(GRAY);

    bool onTime = RhythmInWindow(&cond, pressBeatsWork, pressBeatCountWork);
    const char *judge = "";

    if (!RhythmTellLit(&cond, pressBeatsWork, pressBeatCountWork, 3))
        passUp = 1;

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[2].id)
        {
            if (RhythmTellLit(&cond, pressBeatsWork, pressBeatCountWork, 1))
                drawings[i].currentFrame = 1;
            else
                drawings[i].currentFrame = 0;
        }
        if (drawings[i].texture.id == texture[0].id)
        {
            drawings[i].currentFrame = 1;
            if (state.result == RHYTHM_HIT)
                drawings[i].currentFrame = 2;
        }
    }
}