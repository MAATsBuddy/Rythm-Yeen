#include "game.h"

static const int pressBeats[] = {33, 34, 35, 37, 38, 49, 51, 53, 55, 65, 66, 67, 69, 70, 71, 81, 83, 84, 86, 87, 101};
static const int pressBeatCount = (int)(sizeof pressBeats / sizeof pressBeats[0]);

static int PourTime = 0;
static bool hasHint = false;

static RhythmState state = {
    .result = RHYTHM_IDLE,
    .resultTimer = 0,
    .waitingBeat = -1,
    .judgedBeat = -1};

void DrawSpy(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[])
{
    ClearBackground(GRAY);

    bool onTime = RhythmInWindow(&cond, pressBeats, pressBeatCount);
    const char *judge = "";

    DrawCircle(600, 80, 10, (cond.beat % 2) == 1 ? ORANGE : BLUE);
    DrawCircle(700, 80, 10, (cond.beat % 2) == 0 ? ORANGE : BLUE);

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[2].id)
        {
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 8) && passUp)
            {
                drawings[i].currentFrame = 1;
                drawings[i].frameCounter = 0.2;
            }
            if (drawings[i].frameCounter < 0)
                drawings[i].currentFrame = 0;
            else
                drawings[i].frameCounter -= GetFrameTime();
        }
        if (drawings[i].texture.id == texture[0].id)
        {
            if (PourTime <= 0)
                drawings[i].currentFrame = 0;
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 1) || RhythmTellLit(&cond, pressBeats, pressBeatCount, 0))
            {
                drawings[i].currentFrame = 1;
            }
            if (PourTime > 0)
                drawings[i].currentFrame = 2;
        }
    }

    if (state.result == RHYTHM_HIT || state.result == RHYTHM_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (state.result == RHYTHM_MISS)
        judge = "miss";

    if (judge[0] != '\0')
        DrawText(judge, 300 - MeasureText(judge, 20) / 2, 460, 20, BLACK);
}

void UpdateSpy(Conductor *cond, float dt, Sound fxQuickPour)
{
    RhythmUpdate(&state, cond, pressBeats, pressBeatCount, dt);
    SetSoundVolume(fxQuickPour, 2.0f);

    if (IsKeyPressed(KEY_Z))
    {
        PlaySound(fxQuickPour);
        PourTime = 3;
    }
}