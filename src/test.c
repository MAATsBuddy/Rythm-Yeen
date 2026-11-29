#include "structures.h"

#include <math.h>

enum {
    RESULT_IDLE = 0,
    RESULT_HIT = 1,
    RESULT_OFFBEAT = 2,
    RESULT_MISS = 3
};

typedef struct FourthBeat {
    int index;
    float time;
    float secondsFromBeat;
} FourthBeat;

static float HitWindow(const Conductor *cond) {
    return cond->crotchet * 0.25f;
}

// Nearest 4th beat of a 4-beat bar. secondsFromBeat is negative when early.
static FourthBeat NearestFourthBeat(const Conductor *cond) {
    float beat = cond->crotchet;
    float bar = beat * 4.0f;
    float firstFourth = beat * 3.0f;
    FourthBeat nearest = {0};

    if (cond->songPos <= firstFourth) {
        nearest.index = 3;
        nearest.time = firstFourth;
        nearest.secondsFromBeat = cond->songPos - firstFourth;
        return nearest;
    }

    float sinceFirst = cond->songPos - firstFourth;
    float intoBar = fmodf(sinceFirst, bar);
    int barsPassed = (int)(sinceFirst / bar);
    float previousTime = firstFourth + barsPassed * bar;

    nearest.index = 3 + barsPassed * 4;
    nearest.time = previousTime;
    nearest.secondsFromBeat = intoBar;
    if (intoBar > bar * 0.5f) {
        nearest.index += 4;
        nearest.time += bar;
        nearest.secondsFromBeat = intoBar - bar;
    }
    return nearest;
}

void UpdateTest(float *inputTimer, float dt, Conductor *cond, int *response) {
    static int beatWaitingForInput = -1;
    static int beatAlreadyJudged = -1;
    FourthBeat beat = NearestFourthBeat(cond);
    float window = HitWindow(cond);
    bool onTime = fabsf(beat.secondsFromBeat) <= window;

    if (*inputTimer > 0)
        *inputTimer -= dt;

    if (onTime && beatAlreadyJudged != beat.index)
        beatWaitingForInput = beat.index;

    if (IsKeyPressed(KEY_Z)) {
        cond->inputDiff = beat.secondsFromBeat;
        *response = onTime ? RESULT_HIT : RESULT_OFFBEAT;
        *inputTimer = cond->crotchet;
        // A press in the window, or after that window opened, settles the beat.
        if (onTime || beatWaitingForInput == beat.index) {
            beatAlreadyJudged = beat.index;
            beatWaitingForInput = -1;
        }
    }

    if (beatWaitingForInput >= 0) {
        float windowEnd = beatWaitingForInput * cond->crotchet + window;
        float sinceWindowClosed = cond->songPos - windowEnd;
        bool windowJustClosed = sinceWindowClosed > 0.0f && sinceWindowClosed <= cond->crotchet;
        bool windowClosedLongAgo = sinceWindowClosed > cond->crotchet;

        if (windowJustClosed) {
            *response = RESULT_MISS;
            *inputTimer = cond->crotchet * 0.5f;
            beatAlreadyJudged = beatWaitingForInput;
            beatWaitingForInput = -1;
        } else if (windowClosedLongAgo) {
            beatAlreadyJudged = beatWaitingForInput;
            beatWaitingForInput = -1;
        }
    }

    if (*inputTimer < 0) {
        *inputTimer = 0;
        *response = RESULT_IDLE;
    }
}

void DrawTest(const Conductor cond, Music music, float inputTimer, float percentPlayed, int response) {
    FourthBeat beat = NearestFourthBeat(&cond);
    bool onTime = fabsf(beat.secondsFromBeat) <= HitWindow(&cond);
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
        bool isCurrentBeat = cond.beat % 4 == step;
        DrawCircle(250 + step * 100, 400, 40, isCurrentBeat ? ORANGE : DARKBLUE);
    }

    if (response == RESULT_HIT) {
        circle = YELLOW;
        letter = BLACK;
    } else if (response == RESULT_OFFBEAT || response == RESULT_MISS) {
        circle = RED;
    } else if (onTime) {
        circle = ORANGE;
        letter = BLACK;
    }

    DrawCircle(550, 400, 40, circle);
    DrawText("Z", 550 - MeasureText("Z", 20) / 2, 390, 20, letter);

    if (response == RESULT_HIT || response == RESULT_OFFBEAT)
        judge = TextFormat("%+.0f ms", cond.inputDiff * 1000.0f);
    else if (response == RESULT_MISS)
        judge = "miss";

    if (judge[0] != '\0')
        DrawText(judge, 550 - MeasureText(judge, 20) / 2, 460, 20, BLACK);
}
