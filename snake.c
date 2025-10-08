#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#include "types.h"
#include "environment.h"
#include "window.h"

WINDOW *logwin = NULL;
int g_level = 1;

int main() {
    srandom((unsigned)time(NULL));
    initscr();      /* Инициализация, вход в режим ncurses */
    raw();          /* Отключение буферизации по строкам, мгновенное отображение результатов */
    noecho();       /* Не отображать управляющие символы на терминале, например, Ctrl+C */
    keypad(stdscr, TRUE);   /* Разрешить пользователю использовать клавиатуру в терминале */
    curs_set(0);    /* Установка видимости курсора, 0 - невидимый, 1 - видимый, 2 - полностью видимый */
    refresh();      /* Запись содержимого виртуального экрана на дисплей и обновление */

    INITRUNLOG();

    RUNLOG(" Press 'q' or 'Q' to quit.");
    RUNLOG("  Press 'w/s/a/d' or 'W/S/A/D' to move the snake.");
    RUNLOG("Info:");

    /* Создание игрового окна */
    WINDOW *gwin = newgamew();      
    struct TSnake *psnake = initsnake();
    drawsnakew(gwin, psnake);

    while (refreshgamew(gwin, psnake) >= 0);

    getch();

    destroysnake(psnake);
    delwin(gwin);
    DESTROYRUNLOG();
    endwin();

    return 0;
}





