#include "rhythm.h"

#include <math.h>

float RhythmHitWindow(const Conductor *cond) {
    return cond->crotchet * 0.25f;
}

RhythmPress RhythmNearestPress(const Conductor *cond, RhythmChart chart) {
    RhythmPress nearest = {-1, 0.0f, 0.0f};

    for (int i = 0; i < chart.count; i++) {
        float time = chart.beats[i] * cond->crotchet;
        float secondsFromBeat = cond->songPos - time;
        bool closer = nearest.index < 0 || fabsf(secondsFromBeat) < fabsf(nearest.secondsFromBeat);
        if (!closer)
            continue;
        nearest.index = chart.beats[i];
        nearest.time = time;
        nearest.secondsFromBeat = secondsFromBeat;
    }
    return nearest;
}

bool RhythmTellLit(const Conductor *cond, RhythmChart chart, int beatsBeforePress) {
    for (int i = 0; i < chart.count; i++) {
        if (chart.beats[i] - cond->beat == beatsBeforePress)
            return true;
    }
    return false;
}

void RhythmRememberNextPress(Conductor *cond, RhythmChart chart) {
    float nextTime = -1.0f;

    for (int i = 0; i < chart.count; i++) {
        float time = chart.beats[i] * cond->crotchet;
        if (time < cond->songPos)
            continue;
        if (nextTime < 0.0f || time < nextTime)
            nextTime = time;
    }
    if (nextTime >= 0.0f)
        cond->nextBeatTime = nextTime;
}

void RhythmUpdate(RhythmState *state, RhythmChart chart, Conductor *cond, float *inputTimer, float dt, int *response) {
    RhythmPress beat = RhythmNearestPress(cond, chart);
    float window = RhythmHitWindow(cond);
    bool onTime = beat.index >= 0 && fabsf(beat.secondsFromBeat) <= window;

    RhythmRememberNextPress(cond, chart);

    if (*inputTimer > 0)
        *inputTimer -= dt;

    if (onTime && state->beatAlreadyJudged != beat.index) {
        state->beatWaitingForInput = beat.index;
        *response = RHYTHM_IDLE;
        *inputTimer = 0;
    }

    if (IsKeyPressed(KEY_Z)) {
        cond->inputDiff = beat.secondsFromBeat;
        *response = onTime ? RHYTHM_HIT : RHYTHM_OFFBEAT;
        *inputTimer = cond->crotchet;
        // A press in the window, or after that window opened, settles the beat.
        if (onTime || state->beatWaitingForInput == beat.index) {
            state->beatAlreadyJudged = beat.index;
            state->beatWaitingForInput = -1;
        }
    }

    if (state->beatWaitingForInput >= 0) {
        float windowEnd = state->beatWaitingForInput * cond->crotchet + window;
        float sinceWindowClosed = cond->songPos - windowEnd;
        bool windowJustClosed = sinceWindowClosed > 0.0f && sinceWindowClosed <= cond->crotchet;
        bool windowClosedLongAgo = sinceWindowClosed > cond->crotchet;

        if (windowJustClosed) {
            *response = RHYTHM_MISS;
            *inputTimer = cond->crotchet * 0.5f;
            state->beatAlreadyJudged = state->beatWaitingForInput;
            state->beatWaitingForInput = -1;
        } else if (windowClosedLongAgo) {
            state->beatAlreadyJudged = state->beatWaitingForInput;
            state->beatWaitingForInput = -1;
        }
    }

    if (*inputTimer < 0) {
        *inputTimer = 0;
        *response = RHYTHM_IDLE;
    }
}
