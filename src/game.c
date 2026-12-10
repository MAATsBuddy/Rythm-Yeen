#include "game.h"

static const int pressBeats[] = {
    12, 20, 24, 30, 34, 42, 46, 54, 58, 62, 66, 70, 72, 74, 76, 78, 80, 90, 94, 98, 102, 108, 109};
static const int pressBeatCount = (int)(sizeof pressBeats / sizeof pressBeats[0]);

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

    bool onTime = RhythmInWindow(&cond, pressBeats, pressBeatCount);
    Color circle = BLUE;
    Color letter = RAYWHITE;
    const char *judge = "";

    DrawCircle(600, 80, 10, (cond.beat % 2) == 1 ? ORANGE : BLUE);
    DrawCircle(700, 80, 10, (cond.beat % 2) == 0 ? ORANGE : BLUE);

    if (RhythmTellLit(&cond, pressBeats, pressBeatCount, 3) && passUp)
    {
        InitDrawings(drawings, (Vector2){216.0f, 300.0f}, 3, texture[2], 4.0f);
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
            drawings[i].position.x += 6;
            if (drawings[i].position.x > (GetScreenWidth() + 50.0f))
                drawings[i].active = false;
            if (state.hitPulse && drawings[i].position.x > 550 && drawings[i].position.x < 750)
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
            if (drawings[i].frameCounter >= 0.01f)
            {
                drawings[i].currentFrame = (drawings[i].currentFrame + 1) % drawings[i].frames;
                drawings[i].frameCounter = 0;
            }
        }
        
    }

    if (PourTime > 0)
    {
        PourTime -= 1;
        DrawLineEx((Vector2){650.0f, 100.0f}, (Vector2){650.0f, 340.0f}, 3, BROWN);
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

    DrawText(TextFormat("beat: %d", cond.beat),
             10, 10, 20, BLACK);
}

void UpdateCoffee(Conductor *cond, float dt, Sound fxQuickPour)
{
    RhythmUpdate(&state, cond, pressBeats, pressBeatCount, dt);
    SetSoundVolume(fxQuickPour, 3.0f);

    if (IsKeyPressed(KEY_Z))
    {
        PlaySound(fxQuickPour);
        PourTime = 3;
    }
}