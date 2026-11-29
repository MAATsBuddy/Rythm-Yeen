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
    float inputDiff;
    float nextBeatTime;
} Conductor;

typedef enum MenuAction {
    MENU_NONE,
    MENU_QUIT
} MenuAction;

// Function declarations
void UpdateTest(float *inputTimer, float dt, Conductor *cond, int *response);
void DrawTest(const Conductor cond, Music music, float inputTimer, float percentPlayed, int response);
void DrawMenu(void);
MenuAction UpdateMenu(void);

#endif // struct h