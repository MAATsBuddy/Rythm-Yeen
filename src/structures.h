// struct.h
#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h" // Needed for Vector2, Color, etc.

typedef struct Conductor {
    int bpm;
    float crotchet;
    float songPos;
    float offset;
    int beat;
    int lastBeat;
    bool nextBeat;
} Conductor;

// Function declarations
void UpdateTest(float *inputTimer, float dt, Conductor cond, int *response);
void DrawTest(const Conductor cond, Music music, float inputTimer, float percentPlayed, int response);
void DrawMenu();

#endif // struct h