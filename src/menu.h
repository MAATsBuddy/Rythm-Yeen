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
void DrawWorkTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[]);
void DrawSpyTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[]);
void UpdateTutorial(Conductor *cond, float dt);
MenuAction UpdateMenu(void);
#endif
