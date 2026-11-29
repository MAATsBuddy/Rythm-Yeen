#include "rhythm.h"

#include <math.h>

// Beat 0 is the first beat. Z is checked against each beat in this list.
// Keep the list in ascending order. Presses can sit close together, such as
// 7 and 9: each one still gets the three beats before it as a tell, and two
// tells can be lit at the same time.
static const int pressBeats[] = {3, 7, 9, 12, 13, 14, 18};

static RhythmChart TestChart(void) {
    RhythmChart chart = {pressBeats, (int)(sizeof pressBeats / sizeof pressBeats[0])};
    return chart;
}

void UpdateTest(float *inputTimer, float dt, Conductor *cond, int *response) {
    static RhythmState state = {-1, -1};
    RhythmUpdate(&state, TestChart(), cond, inputTimer, dt, response);
}

void DrawTest(const Conductor cond, Music music, float inputTimer, float percentPlayed, int response) {
    RhythmChart chart = TestChart();
    RhythmPress beat = RhythmNearestPress(&cond, chart);
    bool onTime = beat.index >= 0 && fabsf(beat.secondsFromBeat) <= RhythmHitWindow(&cond);
    Color circle = DARKBLUE;
    Color letter = RAYWHITE;
    const char *judge = "";

    ClearBackground(BLUE);

    DrawText(TextFormat("test\ncrochet: %.2f\nlength: %.2f\nplayed: "
                        "%.2f\nbeat: %d\ninput: %.2f\ndiff: %+.0f ms",
                        cond.crotchet, GetMusicTimeLength(music),
                        GetMusicTimePlayed(music), cond.beat, inputTimer,
                        cond.inputDiff * 1000.0f),
             10, 10, 15, BLACK);

    DrawText(TextFormat("%02.0f:%02d", GetMusicTimePlayed(music) / 60,
                        (int)GetMusicTimePlayed(music) % 60),
             650, 100, 20, BLACK);

    DrawRectangle(200, 100, 400, 12, LIGHTGRAY);
    DrawRectangle(200, 100, (int)(percentPlayed * 400.0f), 12, MAROON);

    for (int step = 0; step < 3; step++) {
        bool isTell = RhythmTellLit(&cond, chart, 3 - step);
        DrawCircle(250 + step * 100, 400, 40, isTell ? ORANGE : DARKBLUE);
    }

    if (response == RHYTHM_HIT) {
        circle = YELLOW;
        letter = BLACK;
    } else if (response == RHYTHM_OFFBEAT || response == RHYTHM_MISS) {
        circle = RED;
    } else if (onTime) {
        circle = ORANGE;
        letter = BLACK;
    }

    DrawCircle(550, 400, 40, circle);
    DrawText("Z", 550 - MeasureText("Z", 20) / 2, 390, 20, letter);

    if (response == RHYTHM_HIT || response == RHYTHM_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (response == RHYTHM_MISS)
        judge = "miss";

    if (judge[0] != '\0')
        DrawText(judge, 550 - MeasureText(judge, 20) / 2, 460, 20, BLACK);
}
