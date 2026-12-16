#include "game.h"

static const int pressBeats[] = {
    12, 20, 24, 30, 34, 42, 46, 54, 58, 62, 66, 70, 72, 74, 76, 78, 80, 85, 90, 94, 98, 102, 109, 110};
static const int pressBeatCount = (int)(sizeof pressBeats / sizeof pressBeats[0]);

static int PourTime = 0;
static int LeverSide = 1;
static bool hasHint = false;

static RhythmState state = {
    .result = RHYTHM_IDLE,
    .resultTimer = 0,
    .waitingBeat = -1,
    .judgedBeat = -1};

void DrawCoffee(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[], Score score)
{
    ClearBackground(GRAY);

    bool onTime = RhythmInWindow(&cond, pressBeats, pressBeatCount);
    const char *judge = "";

    if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 3) && cond.passUp)
    {
        InitDrawings(drawings, (Vector2){10.0f, 300.0f}, 3, texture[2], 4.0f);
    }

    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (!drawings[i].active)
            continue;
        if (drawings[i].texture.id == texture[5].id)
        {
            drawings[i].currentFrame = (cond.beat % 2) == 1 ? 1 : 0;
        }
        if (drawings[i].texture.id == texture[4].id)
        {
            if (LeverSide == 1)
                drawings[i].currentFrame = 0;
            else
                drawings[i].currentFrame = 2;
            if (IsKeyPressed(KEY_Z))
            {
                drawings[i].currentFrame = 1;
                LeverSide = LeverSide * -1;
            }
        }
        if (drawings[i].texture.id == texture[2].id)
        {
            drawings[i].position.x += 9;
            if (drawings[i].position.x > (GetScreenWidth() + 50.0f))
                drawings[i].active = false;
            if (state.hitPulse && drawings[i].position.x > 480 && drawings[i].position.x < 800)
            {
                if (state.result == RHYTHM_HIT && drawings[i].currentFrame == 0)
                    drawings[i].currentFrame = 1;
                if (state.result == RHYTHM_OFFBEAT && drawings[i].currentFrame == 0)
                    drawings[i].currentFrame = 2;
            }
            if (PourTime > 0 && drawings[i].position.x > 590 && drawings[i].position.x < 690)
                drawings[i].position.x -= 9;
        }
        if (drawings[i].texture.id == texture[1].id)
        {
            drawings[i].frameCounter += GetFrameTime();
            if (drawings[i].frameCounter >= 0.005f)
            {
                drawings[i].currentFrame = (drawings[i].currentFrame + 1) % drawings[i].frames;
                drawings[i].frameCounter -= 0.005f;
            }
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

    if (PourTime > 0)
    {
        PourTime -= 1;
        DrawLineEx((Vector2){650.0f, 200.0f}, (Vector2){650.0f, 305.0f}, 3, BROWN);
    }

    if (state.result == RHYTHM_HIT || state.result == RHYTHM_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (state.result == RHYTHM_MISS)
        judge = "miss";

    if (judge[0] != '\0')
        DrawText(judge, 550 - MeasureText(judge, 20) / 2, 160, 20, RAYWHITE);

    if (judge[0] != '\0')
    {
        if(judge == "miss" || state.result == RHYTHM_OFFBEAT)
        {
            DrawText("errou", 500 - MeasureText("errou", 20) / 2, 200, 30, RED);
            if(state.hitPulse)
                score.currentScore -= 1;
        }
        else
        {
            if (cond.inputDiff * 1000.0f > 50 || cond.inputDiff * 1000.0f < -50)
            {            
                if (judge[0] == '+')
                    DrawText("Bom (tarde)", 500 - MeasureText("Bom (tarde)", 20) / 2, 200, 30, GREEN);
                else
                    DrawText("Bom (cedo)", 500 - MeasureText("Bom (cedo)", 20) / 2, 200, 30, GREEN);
                if(state.hitPulse)
                    score.currentScore += 2;
            }
            else
            {
                DrawText("Perfeito", 500 - MeasureText("Perfeito", 20) / 2, 200, 30, YELLOW);
                if(state.hitPulse)
                    score.currentScore += 3;
            }
        }
    }
    DrawText("Você (Z)", 440 - MeasureText("Z", 20) / 2, 460, 20, RAYWHITE);
}

void UpdateCoffee(Conductor *cond, float dt, Sound fxQuickPour)
{
    RhythmUpdate(&state, cond, pressBeats, pressBeatCount, dt);
    SetSoundVolume(fxQuickPour, 2.0f);

    if (IsKeyPressed(KEY_Z))
    {
        PlaySound(fxQuickPour);
        PourTime = 3;
    }
}