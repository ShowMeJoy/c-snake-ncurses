#ifndef WINDOW_H
#define WINDOW_H

#include <ncurses.h>
#include "types.h"

WINDOW *newgamew();
WINDOW *newlogw();
void runlog(WINDOW *win, char *str);
void cleanline(WINDOW *win, int y, int x);
void drawsnakew(WINDOW *win, struct TSnake *psnake);
void drawminew(WINDOW *win, struct Mine *pmine, struct TSnake *psnake);
void drawfoodw(WINDOW *win, struct TFood *pfood, struct TSnake *psnake);
int refreshgamew(WINDOW *win, struct TSnake *psnake);
void gameover(WINDOW *win, char *str);

#endif