#ifndef MAIN_H
#define MAIN_H

#include "raylib.h"

#define MAX_DRAWINGS 15

typedef struct Drawing
{
    bool active;
    Texture2D texture;
    Vector2 position;
    float size;
    int frames;
    Rectangle frameRec;
    float frameWidth;
    int currentFrame;
    float frameCounter;
} Drawing;

typedef struct Score
{
    int currentScore;
    int CoffeeHighScore;
    int PunchHighScore;
    int IntelHighScore;
} Score;

void DrawDrawings(Drawing drawings[]);
void InitDrawings(Drawing drawings[], Vector2 position, int frames, Texture2D texture, float size);

#endif
