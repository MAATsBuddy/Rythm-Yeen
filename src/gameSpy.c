#include "game.h"

static const int pressBeats[] = {33, 34, 35, 37, 38, 49, 51, 53, 55, 65, 66, 67, 69, 70, 71, 81, 83, 84, 86, 87, 101};
static const int pressBeatCount = (int)(sizeof pressBeats / sizeof pressBeats[0]);

static bool hasHint = false;
static bool Barks[8] = {false, false, false, false, false, false, false, false};
static bool Hips[8] = {false, false, false, false, false, false, false, false};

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
            if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 8) && cond.passUp)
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
            if (IsKeyPressed(KEY_Z))
            {
                drawings[i].frameCounter = 0.2f;
                Hips[(state.result == RHYTHM_HIT && cond.inputDiff < 0) ? (cond.beat + 1) % 8 : cond.beat % 8] = true;
            }

            if (drawings[i].frameCounter > 0)
            {
                drawings[i].currentFrame = 1;
                drawings[i].position.y = 451 + (drawings[i].frameCounter * 30);
                drawings[i].frameCounter -= GetFrameTime();
            }
            DrawText("Você (Z)", 650 - MeasureText("Z", 20) / 2, 300 + (drawings[i].frameCounter * 30), 20, BLACK);
        }
    }

    for(int i = 0; i < 8; i++)
    {
        if(Barks[i])
        {
            DrawText("Bark", 290 + (i * 60), 80, 20, BLACK);
        }
        if(Hips[i])
        {
            DrawText("Hip", 290 + (i * 60), 120, 20, DARKGRAY);
        }
    }
    if((cond.beat-8) % 16 == 0)
    {
        for(int i = 0; i < 8; i++)
        {
            Barks[i] = false;
            Hips[i] = false;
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
            DrawText("errou", 680 - MeasureText("errou", 20) / 2, 250, 30, RED);
        }
        else
        {
            if (cond.inputDiff * 1000.0f > 50 || cond.inputDiff * 1000.0f < -50)
            {            
                if (judge[0] == '+')
                    DrawText("Bom (tarde)", 680 - MeasureText("Bom (tarde)", 20) / 2, 250, 30, GREEN);
                else
                    DrawText("Bom (cedo)", 680 - MeasureText("Bom (cedo)", 20) / 2, 250, 30, GREEN);
            }
            else
                DrawText("Perfeito", 680 - MeasureText("Perfeito", 20) / 2, 250, 30, YELLOW);
        }
    }
}

void UpdateSpy(Conductor *cond, float dt, Sound fxHip1, Sound fxHip2, Sound fxHip3, Sound fxBark1, Sound fxBark2)
{
    RhythmUpdate(&state, cond, pressBeats, pressBeatCount, dt);
    SetSoundVolume(fxHip1, 0.6f);
    SetSoundVolume(fxHip2, 0.6f);
    SetSoundVolume(fxHip3, 0.6f);
    SetSoundVolume(fxBark1, 0.4f);
    SetSoundVolume(fxBark2, 0.4f);
    int rand = 0;

    if(RhythmTellLit(cond, pressBeats, pressBeatCount, 8) && cond->passUp)
    {
        rand = GetRandomValue(1, 2);
        if (rand == 1)
            PlaySound(fxBark1);
        else
            PlaySound(fxBark2);
    }

    if (IsKeyPressed(KEY_Z))
    {
        rand = GetRandomValue(1, 3);
        if (rand == 1)
            PlaySound(fxHip1);
        else if (rand == 2)
            PlaySound(fxHip2);
        else
            PlaySound(fxHip3);
    }
}