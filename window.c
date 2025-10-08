#include "window.h"
#include "types.h"
#include "environment.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

time_t last_mine_time = 0;

WINDOW *newgamew() {

    WINDOW *local_win = newwin(GAMEWIN_YLEN, GAMEWIN_XLEN, 0, 0);
    box(local_win, 0, 0);    // рамка по контуру
    wrefresh(local_win);     // отрисовать окно
    return local_win;
}

WINDOW *newlogw() {
    /* Параметры: высота, ширина, начальная позиция (y,x) окна */
    WINDOW *win = newwin(LOGWIN_YLEN, LOGWIN_XLEN, GAMEWIN_YLEN + 2, 3);

    /* Параметры: известный указатель на окно, 0 и 0 - это начальные позиции строки и столбца символов по умолчанию */
    box(win, 0, 0);

    mvwprintw(win, 0, 2, " LOG ");
    wrefresh(win);

    return win;
}

void runlog(WINDOW *win, char *str) {
    static char logbuf[LOGBUF_NUM][LOGBUF_LEN];
    static int index = 0;

    /* copy safely */
    strncpy(logbuf[index], str, LOGBUF_LEN - 1);
    logbuf[index][LOGBUF_LEN - 1] = '\0';

    /* рисуем буфер в окне: самый старый вверху, самый новый внизу */
    int start = (index + 1) % LOGBUF_NUM; // oldest
    for (int i = 0; i < LOGBUF_NUM; ++i) {
        int idx = (start + i) % LOGBUF_NUM;
        cleanline(win, i + 1, 1);
        mvwprintw(win, i + 1, 1, "%s", logbuf[idx]);
    }
    wrefresh(win);

    index = (index + 1) % LOGBUF_NUM;
}

void cleanline(WINDOW *win, int y, int x) {
    /* Make sure there's room for null terminator */
    char EMPTYLINE[LOGBUF_LEN];
    if (LOGBUF_LEN <= 0) return;
    memset(EMPTYLINE, ' ', LOGBUF_LEN - 1);
    EMPTYLINE[LOGBUF_LEN - 1] = '\0';   // null-terminate

    mvwprintw(win, y, x, "%s", EMPTYLINE);
    // НЕ дергать wrefresh каждый раз — пусть вызывающий обновит окно,
    // но для простоты оставим:
    wrefresh(win);
}

void drawsnakew(WINDOW *win, struct TSnake *psnake) {
    static int taily = 0;
    static int tailx = 0;
    if (taily != 0 && tailx != 0) {
        mvwaddch(win, taily, tailx, ' ');
    }

    /* #define GetSnakeTail(s)  ((s)->head->front) */
    struct TSnakeNode *psnode = GetSnakeTail(psnake);

    for (int i = 0; i < psnake->length; ++i) {
        mvwaddch(win, psnode->y, psnode->x, SHAPE_SNAKE);
        psnode = psnode->front;
    }
    taily = GetSnakeTail(psnake)->y;
    tailx = GetSnakeTail(psnake)->x;

    wrefresh(win);
}

/* Реализация ядра игры */
int refreshgamew(WINDOW *win, struct TSnake *psnake) {
    static TBool ffood = False;
    struct TFood pfood;
    time_t now = time(NULL);
    struct Mine pmine;

    /* При запуске игры или когда еда съедена, ffood=False, и выполняется drawfoodw для перерисовки еды */
    if (!ffood) {
        drawfoodw(win, &pfood, psnake);
        ffood = True;
    }
    
    /* */
    if (difftime(now, last_mine_time) >= 5) {
        drawminew(win, &pmine, psnake);
        last_mine_time = now;
    }
    int key = -1;

    fd_set set;
    FD_ZERO(&set);
    FD_SET(0, &set);

    struct timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = (6 - (int)(g_level/3)) * 100*1000;

    /* 
       Далее мы будем использовать системный вызов select, 
       который будет слушать серию вводов с клавиатуры и мыши. 
       Мы используем `key=getch()` и `switch` для определения типа ввода. 
       Второй `switch` используется для отображения уровня и текущей скорости движения змейки.
    */ 
    if (select(1, &set, NULL, NULL, &timeout) < 0) {
        return -1;
    }

    if (FD_ISSET(0, &set)) {
        while ((key = getch()) == -1);

        switch (key) {
            case 'w':
            case 'W':
                if (psnake->dir != DIR_DOWN) psnake->dir = DIR_UP;
                break;
            
            case 's':
            case 'S':
                if (psnake->dir != DIR_UP) psnake->dir = DIR_DOWN;
                break;
            
            case 'a':
            case 'A':
                if (psnake->dir != DIR_RIGHT) psnake->dir = DIR_LEFT;
                break;

            case 'd':
            case 'D':
                if (psnake->dir != DIR_LEFT) psnake->dir = DIR_RIGHT;
                break;

            case 'q':
            case 'Q':
                RUNLOG("Quit game!");
                gameover(win, "Quit Game!");
                return -1;

            default:
                break;
        }
    }
    movesnake(psnake);
    drawsnakew(win, psnake);
    switch (checksnake(&pfood, psnake, &pmine)) {
    case 0:
        break;

    // Еда съедена, установить ffood в 0 для перерисовки еды.
    case 1:
        ffood = False;
        if (++g_level > MAXLEVEL) {
            RUNLOG("Win!!!");
            gameover(win, "Win!!!");
            return -1;
        }
        mvwprintw(win, GAMEWIN_YLEN-1, 2, " Level: %d ", g_level);
        mvwprintw(win, GAMEWIN_YLEN-1, 30, " Speed: %d ", (int)(g_level/3));
        wrefresh(win);
        RUNLOG("Level UP!");
        snakegrowup(&pfood, psnake);
        break;
    
    case -1:
        RUNLOG("YOU ARE BOMBED!!!");
        gameover(win, "Game over!");
        return -1;

    default:
        RUNLOG("Game over!");
        gameover(win, "Game over!");
        return -1;
    }
    return 1;
}

// Спавн еды
void drawfoodw(WINDOW *win, struct TFood *pfood, struct TSnake *psnake)  {
    
    do {
        pfood->y = random() % (GAMEWIN_YLEN - 2) + 1;
        pfood->x = random() % (GAMEWIN_XLEN - 2) + 1;
    } while (False == checkfood(pfood, psnake));
    checkfood(pfood, psnake);

    mvwaddch(win, pfood->y, pfood->x, SHAPE_FOOD);
    wrefresh(win); 
}

// Спавн мин
void drawminew(WINDOW *win, struct Mine *pmine, struct TSnake *psnake) {
    pmine->y = random() % (GAMEWIN_YLEN - 2) + 1;
    pmine->x = random() % (GAMEWIN_XLEN - 2) + 1;
    
    mvwaddch(win, pmine->y, pmine->x, SHAPE_MINE);
    wrefresh(win);
}

// Конец игры
void gameover(WINDOW *win, char *str) {
    mvwprintw(win, (int)(GAMEWIN_YLEN/2), (GAMEWIN_XLEN/2 - strlen(str)/2), str);
    mvwprintw(win, (int)(GAMEWIN_YLEN/2 + 1), 20, "Press any key to quit...");
    wrefresh(win);
}