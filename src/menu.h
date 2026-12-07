#ifndef MENU_H
#define MENU_H

#include "raylib.h"
#include "rhythm.h"
#include "main.h"

typedef enum MenuAction
{
    MENU_NONE,
    MENU_QUIT
} MenuAction;

void DrawMenu(void);
void DrawCoffeeTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[]);
MenuAction UpdateMenu(void);
void UpdateTutorial(Conductor *cond, float dt, Sound fxCoffeeHint, Sound fxQuickPour);

#endif
