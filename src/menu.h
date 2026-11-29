#ifndef MENU_H
#define MENU_H

#include "raylib.h"

typedef enum MenuAction {
    MENU_NONE,
    MENU_QUIT
} MenuAction;

void DrawMenu(void);
MenuAction UpdateMenu(void);

#endif
