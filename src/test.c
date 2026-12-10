#include "test.h"

// Beat 0 is the first beat. Add a number here to ask for another Z press.
// The three beats before each number light the warning circles.
static const int pressBeats[] = {3, 7, 9, 12, 13, 14, 18, 25, 27, 28, 30};
static const int pressBeatCount = (int)(sizeof pressBeats / sizeof pressBeats[0]);

static RhythmState state = {
    .result = RHYTHM_IDLE,
    .resultTimer = 0,
    .waitingBeat = -1,
    .judgedBeat = -1};

void UpdateTest(Conductor *cond, float dt)
{
    RhythmUpdate(&state, cond, pressBeats, pressBeatCount, dt);
}

void DrawTest(const Conductor cond, Music music)
{
    bool onTime = RhythmInWindow(&cond, pressBeats, pressBeatCount);
    float played = GetMusicTimePlayed(music) / GetMusicTimeLength(music);
    Color circle = DARKBLUE;
    Color letter = RAYWHITE;
    const char *judge = "";

    if (played > 1.0f)
        played = 1.0f;

    ClearBackground(BLUE);

    DrawText(TextFormat("beat: %d\ncrochet: %.2f\nplayed: %.2f\ndiff: %+.0f ms\nhitPulse: %d",
                        cond.beat, cond.crotchet, GetMusicTimePlayed(music),
                        cond.inputDiff * 1000.0f, state.hitPulse),
             10, 10, 20, BLACK);

    DrawText(TextFormat("%02.0f:%02d", GetMusicTimePlayed(music) / 60,
                        (int)GetMusicTimePlayed(music) % 60),
             650, 100, 20, BLACK);

    DrawRectangle(200, 100, 400, 12, LIGHTGRAY);
    DrawRectangle(200, 100, (int)(played * 400.0f), 12, MAROON);

    for (int step = 0; step < 3; step++)
    {
        bool isTell = RhythmTellLit(&cond, pressBeats, pressBeatCount, 3 - step);
        DrawCircle(250 + step * 100, 400, 40, isTell ? ORANGE : DARKBLUE);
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

    DrawCircle(550, 400, 40, circle);
    DrawText("Z", 550 - MeasureText("Z", 20) / 2, 390, 20, letter);

    if (state.result == RHYTHM_HIT || state.result == RHYTHM_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (state.result == RHYTHM_MISS)
        judge = "miss";

    if (judge[0] != '\0')
        DrawText(judge, 550 - MeasureText(judge, 20) / 2, 460, 20, BLACK);
}
