#include "game.h"

static const int pressBeats[] = {10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60};
static const int pressBeatCount = (int)(sizeof pressBeats / sizeof pressBeats[0]);

static int PourTime = 0;
static bool hasHint = false;

static RhythmState state = {
    .result = RHYTHM_IDLE,
    .resultTimer = 0,
    .waitingBeat = -1,
    .judgedBeat = -1};

void DrawWork(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[])
{
    ClearBackground(GRAY);

    bool onTime = RhythmInWindow(&cond, pressBeats, pressBeatCount);
    const char *judge = "";

    if (!RhythmTellLit(&cond, pressBeats, pressBeatCount, 3))
        passUp = 1;

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[2].id)
        {
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 1))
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

void UpdateWork(Conductor *cond, float dt, Sound fxQuickPour, Sound fxCoffeeHint)
{
    RhythmUpdate(&state, cond, pressBeats, pressBeatCount, dt);
    SetSoundVolume(fxCoffeeHint, 3.0f);
    SetSoundVolume(fxQuickPour, 2.0f);

    if (IsKeyPressed(KEY_Z))
    {
        PlaySound(fxQuickPour);
        PourTime = 3;
    }
    if (RhythmTellLit(cond, pressBeats, pressBeatCount, 3) && passUp)
    {
        PlaySound(fxCoffeeHint);
    }
}