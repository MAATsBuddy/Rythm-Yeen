#ifndef RHYTHM_H
#define RHYTHM_H

#include "raylib.h"

typedef struct Conductor {
    int bpm;
    float crotchet;
    float songPos;
    float offset;
    int beat;
    int lastBeat;
    bool nextBeat;
    float inputDiff;
    float nextBeatTime;
} Conductor;

typedef struct RhythmChart {
    const int *beats;
    int count;
} RhythmChart;

typedef struct RhythmPress {
    int index;
    float time;
    float secondsFromBeat;
} RhythmPress;

typedef struct RhythmState {
    int beatWaitingForInput;
    int beatAlreadyJudged;
} RhythmState;

enum {
    RHYTHM_IDLE = 0,
    RHYTHM_HIT = 1,
    RHYTHM_OFFBEAT = 2,
    RHYTHM_MISS = 3
};

void UpdateTest(float *inputTimer, float dt, Conductor *cond, int *response);
void DrawTest(const Conductor cond, Music music, float inputTimer, float percentPlayed, int response);
float RhythmHitWindow(const Conductor *cond);
RhythmPress RhythmNearestPress(const Conductor *cond, RhythmChart chart);
bool RhythmTellLit(const Conductor *cond, RhythmChart chart, int beatsBeforePress);
void RhythmRememberNextPress(Conductor *cond, RhythmChart chart);
void RhythmUpdate(RhythmState *state, RhythmChart chart, Conductor *cond, float *inputTimer, float dt, int *response);

#endif
