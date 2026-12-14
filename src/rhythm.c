#include "rhythm.h"

#include <math.h>

int lastBeat = 1;
bool passUp = false;

typedef struct Press
{
    int index;
    float secondsFromBeat;
} Press;

Conductor InitConductor(int bpm)
{
    Conductor cond = {0};
    cond.bpm = bpm;
    cond.offset = 0.55f;
    cond.crotchet = 60.0f / (float)bpm;
    cond.hitWindow = 0.3f;
    return cond;
}

void UpdateConductor(Conductor *cond, Music music)
{
    cond->songPos = GetMusicTimePlayed(music) + cond->offset;
    cond->beat = (int)(cond->songPos / cond->crotchet);
}

static float HitWindow(const Conductor *cond)
{
    return cond->crotchet * cond->hitWindow;
}

static Press NearestPress(const Conductor *cond, const int *beats, int beatCount)
{
    Press nearest = {-1, 0.0f};

    for (int i = 0; i < beatCount; i++)
    {
        float secondsFromBeat = cond->songPos - beats[i] * cond->crotchet;
        bool closer = nearest.index < 0 || fabsf(secondsFromBeat) < fabsf(nearest.secondsFromBeat);
        if (!closer)
            continue;
        nearest.index = beats[i];
        nearest.secondsFromBeat = secondsFromBeat;
    }
    return nearest;
}

bool RhythmTellLit(const Conductor *cond, const int *beats, int beatCount, int beatsBeforePress)
{
    for (int i = 0; i < beatCount; i++)
    {
        if (beats[i] - cond->beat == beatsBeforePress)
            return true;
    }
    return false;
}

bool RhythmInWindow(const Conductor *cond, const int *beats, int beatCount)
{
    Press beat = NearestPress(cond, beats, beatCount);
    return beat.index >= 0 && fabsf(beat.secondsFromBeat) <= HitWindow(cond);
}

void RhythmUpdate(RhythmState *state, Conductor *cond, const int *beats, int beatCount, float dt)
{
    Press beat = NearestPress(cond, beats, beatCount);
    float window = HitWindow(cond);
    bool onTime = beat.index >= 0 && fabsf(beat.secondsFromBeat) <= window;

    if (state->resultTimer > 0)
        state->resultTimer -= dt;

    if (onTime && state->judgedBeat != beat.index)
    {
        state->waitingBeat = beat.index;
        state->result = RHYTHM_IDLE;
        state->resultTimer = 0;
    }

    state->hitPulse = false;
    if (IsKeyPressed(KEY_Z))
    {
        cond->inputDiff = beat.secondsFromBeat;
        state->result = onTime ? RHYTHM_HIT : RHYTHM_OFFBEAT;
        state->resultTimer = cond->crotchet;
        if (onTime || state->waitingBeat == beat.index)
        {
            state->judgedBeat = beat.index;
            state->waitingBeat = -1;
        }
        state->hitPulse = true;
    }

    if (state->waitingBeat >= 0)
    {
        float sinceWindowClosed = cond->songPos - (state->waitingBeat * cond->crotchet + window);
        bool windowJustClosed = sinceWindowClosed > 0.0f && sinceWindowClosed <= cond->crotchet;
        bool windowClosedLongAgo = sinceWindowClosed > cond->crotchet;

        if (windowJustClosed)
        {
            state->result = RHYTHM_MISS;
            state->resultTimer = cond->crotchet * 0.5f;
            state->judgedBeat = state->waitingBeat;
            state->waitingBeat = -1;
        }
        else if (windowClosedLongAgo)
        {
            state->judgedBeat = state->waitingBeat;
            state->waitingBeat = -1;
        }
    }

    if (state->resultTimer < 0)
    {
        state->resultTimer = 0;
        state->result = RHYTHM_IDLE;
    }

//    if(onTime)
//        DrawCircle(600, 180, 50, GREEN);
//    if (state->result == RHYTHM_HIT)
//        DrawCircle(600, 180, 40, BLUE);
//    if (state->result == RHYTHM_OFFBEAT)
//        DrawCircle(600, 180, 40, ORANGE);
//    if (state->result == RHYTHM_MISS)
//        DrawCircle(600, 180, 40, RED);

    cond->passUp = false;

    if (cond->beat != lastBeat)
        cond->passUp = true;

    lastBeat = cond->beat;
}
