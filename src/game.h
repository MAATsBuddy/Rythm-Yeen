#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "rhythm.h"
#include "main.h"

void DrawCoffee(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[]);
void DrawWork(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[]);
void DrawSpy(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[]);
void UpdateCoffee(Conductor *cond, float dt, Sound fxQuickPour, Sound fxCoffeeHint);
void UpdateWork(Conductor *cond, float dt, Sound fxQuickPour, Sound fxCoffeeHint);
void UpdateSpy(Conductor *cond, float dt, Sound fxQuickPour, Sound fxCoffeeHint);


#endif
