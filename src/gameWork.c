#include "game.h"

static const int pressBeats[] = {9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 30, 31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 54, 55, 57, 59, 61, 63, 65, 67, 69, 70, 71, 73, 75, 77, 78, 79, 81, 83, 85, 87, 93, 94, 95};
static const int pressBeatCount = (int)(sizeof pressBeats / sizeof pressBeats[0]);

static int PourTime = 0;
static bool Triple = false;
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

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[7].id)
        {
            drawings[i].currentFrame = 0;
            if (passUp && RhythmTellLit(&cond, pressBeats, pressBeatCount, 0))
                drawings[i].frameCounter = 0.5f;
            if (drawings[i].frameCounter > 0.0f)
            {
                drawings[i].currentFrame = 3;
                drawings[i].frameCounter -= GetFrameTime();
            }
            if (drawings[i].frameCounter > 0.1f)
                drawings[i].currentFrame = 2;
            if (drawings[i].frameCounter > 0.4f)
                drawings[i].currentFrame = 1;
        }
        if (drawings[i].texture.id == texture[6].id)
        {
            drawings[i].currentFrame = 0;
            if (passUp && RhythmTellLit(&cond, pressBeats, pressBeatCount, 1) && !RhythmTellLit(&cond, pressBeats, pressBeatCount, 2))
                drawings[i].frameCounter = 0.5f;
            if (passUp && RhythmTellLit(&cond, pressBeats, pressBeatCount, 2) && RhythmTellLit(&cond, pressBeats, pressBeatCount, 3) && RhythmTellLit(&cond, pressBeats, pressBeatCount, 4))
            {
                    drawings[i].frameCounter = 1.5f;
                    Triple = true;
            }
            if (drawings[i].frameCounter > 0.0f)
            {
                if(Triple)
                    drawings[i].currentFrame = 2;
                else
                    drawings[i].currentFrame = 1;
                drawings[i].frameCounter -= GetFrameTime();
            }
        }
        if (drawings[i].texture.id == texture[14].id)
        {
            drawings[i].currentFrame = 0;
            if (IsKeyPressed(KEY_Z))
                drawings[i].frameCounter = 0.5f;
            if (drawings[i].frameCounter > 0.0f)
            {
                drawings[i].currentFrame = 3;
                drawings[i].frameCounter -= GetFrameTime();
            }
            if (drawings[i].frameCounter > 0.1f)
                drawings[i].currentFrame = 2;
            if (drawings[i].frameCounter > 0.4f)
                drawings[i].currentFrame = 1;
        }
    }

    if (state.result == RHYTHM_HIT || state.result == RHYTHM_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (state.result == RHYTHM_MISS)
        judge = "miss";

    if (judge[0] != '\0')
    {
        if(judge == "miss" || state.result == RHYTHM_OFFBEAT)
        {
            DrawText("errou", 500 - MeasureText(judge, 20) / 2, 200, 30, RED);
        }
        else
        {
            if (cond.inputDiff * 1000.0f > 50 || cond.inputDiff * 1000.0f < -50)
            {            
                if (judge[0] == '+')
                    DrawText("Bom (tarde)", 500 - MeasureText(judge, 20) / 2, 200, 30, GREEN);
                else
                    DrawText("Bom (cedo)", 500 - MeasureText(judge, 20) / 2, 200, 30, GREEN);
            }
            else
                DrawText("Perfeito", 500 - MeasureText(judge, 20) / 2, 200, 30, YELLOW);
        }
    }
    DrawText("Você (Z)", 200 - MeasureText("Z", 20) / 2, 410, 20, BLACK);
}

void UpdateWork(Conductor *cond, float dt, Sound fxQuickPour)
{
    RhythmUpdate(&state, cond, pressBeats, pressBeatCount, dt);
    SetSoundVolume(fxQuickPour, 2.0f);

    if (IsKeyPressed(KEY_Z))
    {
        PlaySound(fxQuickPour);
        PourTime = 3;
    }   
}