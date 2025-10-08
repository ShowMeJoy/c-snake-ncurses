#ifndef TYPES_H
#define TYPES_H

#include <ncurses.h>

#define TBool           int
#define True            1
#define False           0
#define SHAPE_FOOD      '@'     // еда
#define SHAPE_SNAKE     '#'     // тело
#define SHAPE_MINE      'x'     // мина или препятствие
#define GAMEWIN_YLEN    15
#define GAMEWIN_XLEN    60
#define LOGWIN_YLEN     7
#define LOGWIN_XLEN     (GAMEWIN_XLEN)
#define LOGBUF_NUM      (LOGWIN_YLEN-2)
#define LOGBUF_LEN      (GAMEWIN_XLEN-2)

extern WINDOW *logwin;     // Объявление окна лога
#define INITRUNLOG()    logwin = newlogw()      // Создание окна лога с помощью вызова пользовательской функции
#define RUNLOG(str)     runlog(logwin, str)     // Запуск окна лога для отображеня игровых подсказок
#define DESTROYRUNLOG() delwin(logwin)
#define GetSnakeTail(s) ((s)->head->front)

#define MAXLEVEL        12

extern int g_level;        // Уровень игрока

enum TDirection {
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
};

struct TFood {
    int y;
    int x;
};

struct Mine {
    int y;
    int x;
};

struct TSnakeNode {
    int y;
    int x;
    struct TSnakeNode *front;
};

struct TSnake {
    int length;
    struct TSnakeNode *head;
    enum TDirection dir;
};

#endif