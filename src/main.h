#ifndef MAIN_H
#define MAIN_H

#include "raylib.h"

// One sprite. Frames sit side by side in the image, so one frame is
// texture width divided by frames.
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
    int frameCounter;
} Drawing;

void DrawDrawings(Drawing drawings[]);
void InitDrawings(Drawing drawings[], Vector2 position, int frames, Texture2D texture, float size);
void ChangeFrame(Drawing *drawings, int NewFrame);

#endif
