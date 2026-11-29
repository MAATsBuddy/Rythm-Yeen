#include "structures.h"

#include <math.h>

// Beat 0 is the first beat. Z is checked against each beat in this list.
// Keep the list in ascending order. Presses can sit close together, such as
// 7 and 9: each one still gets the three beats before it as a tell, and two
// tells can be lit at the same time.
static const int pressBeats[] = {3, 7, 9, 12, 13, 14, 18};
static const int pressBeatCount = (int)(sizeof pressBeats / sizeof pressBeats[0]);

enum {
    RESULT_IDLE = 0,
    RESULT_HIT = 1,
    RESULT_OFFBEAT = 2,
    RESULT_MISS = 3
};

typedef struct PressBeat {
    int index;
    float time;
    float secondsFromBeat;
} PressBeat;

static float HitWindow(const Conductor *cond) {
    return cond->crotchet * 0.25f;
}

static PressBeat NearestPressBeat(const Conductor *cond) {
    PressBeat nearest = {-1, 0.0f, 0.0f};

    for (int i = 0; i < pressBeatCount; i++) {
        float time = pressBeats[i] * cond->crotchet;
        float secondsFromBeat = cond->songPos - time;
        bool closer = nearest.index < 0 || fabsf(secondsFromBeat) < fabsf(nearest.secondsFromBeat);
        if (!closer)
            continue;
        nearest.index = pressBeats[i];
        nearest.time = time;
        nearest.secondsFromBeat = secondsFromBeat;
    }
    return nearest;
}

static bool TellLit(const Conductor *cond, int beatsBeforePress) {
    for (int i = 0; i < pressBeatCount; i++) {
        if (pressBeats[i] - cond->beat == beatsBeforePress)
            return true;
    }
    return false;
}

static void RememberNextPress(Conductor *cond) {
    float nextTime = -1.0f;

    for (int i = 0; i < pressBeatCount; i++) {
        float time = pressBeats[i] * cond->crotchet;
        if (time < cond->songPos)
            continue;
        if (nextTime < 0.0f || time < nextTime)
            nextTime = time;
    }
    if (nextTime >= 0.0f)
        cond->nextBeatTime = nextTime;
}

void UpdateTest(float *inputTimer, float dt, Conductor *cond, int *response) {
    static int beatWaitingForInput = -1;
    static int beatAlreadyJudged = -1;
    PressBeat beat = NearestPressBeat(cond);
    float window = HitWindow(cond);
    bool onTime = beat.index >= 0 && fabsf(beat.secondsFromBeat) <= window;

    RememberNextPress(cond);

    if (*inputTimer > 0)
        *inputTimer -= dt;

    if (onTime && beatAlreadyJudged != beat.index) {
        beatWaitingForInput = beat.index;
        *response = RESULT_IDLE;
        *inputTimer = 0;
    }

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
    PressBeat beat = NearestPressBeat(&cond);
    bool onTime = beat.index >= 0 && fabsf(beat.secondsFromBeat) <= HitWindow(&cond);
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
        bool isTell = TellLit(&cond, 3 - step);
        DrawCircle(250 + step * 100, 400, 40, isTell ? ORANGE : DARKBLUE);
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
