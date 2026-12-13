#ifndef RHYTHM_H
#define RHYTHM_H

#include "raylib.h"

// Where the song is, measured in beats. Beat 0 is the first beat.
typedef struct Conductor
{
    int bpm;
    float crotchet;
    float songPos;
    float offset;
    int beat;
    float inputDiff;
    float hitWindow;
} Conductor;

// One rhythm game's score for the beat it is currently judging.
typedef struct RhythmState
{
    int result;
    bool hitPulse;
    float resultTimer;
    int waitingBeat;
    int judgedBeat;
} RhythmState;

enum
{
    RHYTHM_IDLE = 0,
    RHYTHM_HIT = 1,
    RHYTHM_OFFBEAT = 2,
    RHYTHM_MISS = 3
};

extern bool passUp;

Conductor InitConductor(int bpm);
void UpdateConductor(Conductor *cond, Music music);
void RhythmUpdate(RhythmState *state, Conductor *cond, const int *beats, int beatCount, float dt);
bool RhythmTellLit(const Conductor *cond, const int *beats, int beatCount, int beatsBeforePress);
bool RhythmInWindow(const Conductor *cond, const int *beats, int beatCount);

#endif
