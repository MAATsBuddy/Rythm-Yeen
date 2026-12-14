#ifndef MENU_H
#define MENU_H

#include "raylib.h"
#include "rhythm.h"
#include "main.h"

typedef enum MenuAction
{
    MENU_NONE,
    MENU_QUIT,
    MENU_COFFEE,
    MENU_WORK,
    MENU_SPY
} MenuAction;

typedef enum Tutorial
{
    TUTORIAL_COFFEE,
    TUTORIAL_WORK,
    TUTORIAL_SPY
} Tutorial;

void DrawMenu(void);
void DrawCoffeeTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[]);
void DrawWorkTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[]);
void DrawSpyTutorial(const Conductor cond, Music music, Drawing drawings[], Texture2D texture[]);
void ResetTutorial(void);
bool UpdateTutorial(Conductor *cond, float dt, Tutorial which);
MenuAction UpdateMenu(void);
#endif
