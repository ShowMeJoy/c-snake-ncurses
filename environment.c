#include "environment.h"
#include "types.h"

#include <stdlib.h>

/* Инициализация очереди змейки */
struct TSnake* initsnake() {
    struct TSnake *psnake = malloc(sizeof(struct TSnake));
    if (!psnake) return NULL;
    psnake->dir = DIR_LEFT;
    psnake->length = 4;

    /* Создаём 4 узла и делаем циклический список */
    struct TSnakeNode *n1 = malloc(sizeof(struct TSnakeNode));
    struct TSnakeNode *n2 = malloc(sizeof(struct TSnakeNode));
    struct TSnakeNode *n3 = malloc(sizeof(struct TSnakeNode));
    struct TSnakeNode *n4 = malloc(sizeof(struct TSnakeNode));
    if (!n1 || !n2 || !n3 || !n4) {
        free(n1); free(n2); free(n3); free(n4); free(psnake);
        return NULL;
    }

    n1->y = 4; n1->x = 50;
    n2->y = 4; n2->x = 51;
    n3->y = 4; n3->x = 52;
    n4->y = 4; n4->x = 53;

    /* связать: голова = n1, tail = n4 -> head (циклично) */
    n1->front = n2;
    n2->front = n3;
    n3->front = n4;
    n4->front = n1;

    psnake->head = n1;
    return psnake;
}

struct TSnakeNode *newsnakenode(struct TSnakeNode **ppsnode, int y, int x) {
    *ppsnode = (struct TSnakeNode *)malloc(sizeof(struct TSnakeNode));
    (*ppsnode)->y = y;
    (*ppsnode)->x = x;
    (*ppsnode)->front = NULL;

    return *ppsnode;
}

/* 
 * Движение змейки
 * Структура TSnake представляет собой обратный связный список с соединенными головой и хвостом.
 * Пример: [a]<-[b]<-[c]<-[d]    a - голова
 *          |              ^     Когда змейка двигается, только голова указывает на d,
 *          `--------------'     и координаты (y,x) d изменяются на позицию, куда движется голова.
 */
void movesnake(struct TSnake *psnake) {
    int hy = psnake->head->y;
    int hx = psnake->head->x;

    psnake->head = GetSnakeTail(psnake);

    switch (psnake->dir) {
    case DIR_UP:
        psnake->head->y = hy - 1;
        psnake->head->x = hx;
        break;

    case DIR_DOWN:
        psnake->head->y = hy + 1;
        psnake->head->x = hx;
        break;

    case DIR_LEFT:
        psnake->head->y = hy;
        psnake->head->x = hx - 1;
        break;

    case DIR_RIGHT:
        psnake->head->y = hy;
        psnake->head->x = hx + 1;
        break;

    default:
        break;
    }
}

/* Увеличение длины тела змейки */
void snakegrowup(struct TFood *pfood, struct TSnake *psnake) {

    /*
     * Выделить память для нового узла змейки (struct TSnakeNode) и присвоить
     * указатель pnode новому узлу. Этот новый узел станет новой головой змейки.
     */ 
    struct TSnakeNode *pnode = (struct TSnakeNode *)malloc(sizeof(struct TSnakeNode));
    
    switch (psnake->dir) {
    case DIR_UP :
        pnode->y = psnake->head->y - 1;
        pnode->x = psnake->head->x;
        break;
    
    case DIR_DOWN:
        pnode->y = psnake->head->y + 1;
        pnode->x = psnake->head->x;
        break;

    case DIR_LEFT:
        pnode->y = psnake->head->y;
        pnode->x = psnake->head->x - 1;
        break;

    case DIR_RIGHT:
        pnode->y = psnake->head->y;
        pnode->x = psnake->head->x + 1;
        
    default:
        break;
    }


    /* Установить указатель front нового узла (pnode) на текущий хвост змейки, 
     * чтобы установить связь между новой головой и хвостом.*/
    pnode->front = GetSnakeTail(psnake);

    /* Установить указатель front текущей головы змейки на новый узел, 
     * чтобы убедиться, что новый узел станет новой головой.*/
    psnake->head->front = pnode;
    psnake->head = pnode;

    // Увеличить длину змейки, чтобы показать, что тело змейки увеличилось на одну единицу.
    ++psnake->length;
}

TBool checkfood(struct TFood *pfood, struct TSnake *psnake) {
    struct TSnakeNode *pnode = GetSnakeTail(psnake);

    for (int i = 0; i < psnake->length; ++i, pnode = pnode->front) {
        if (pfood->y == pnode->y && pfood->x == pnode->x) return False;
    }
    return True;
}


// Проверка на столкновение с границами
int checksnake(struct TFood *pfood, struct TSnake *psnake, struct Mine *pmine) {

    /* Проверка, столкнулись ли координаты головы змейки с верхней,
    нижней, левой или правой границами игрового поля */
    if (psnake->head->y <= 0 || psnake->head->y >= GAMEWIN_YLEN
     || psnake->head->x <= 0 || psnake->head->x >= GAMEWIN_XLEN) {
        return -1;
    }
    
    struct TSnakeNode *pnode = GetSnakeTail(psnake); 

	/* Проверка, столкнулись ли координаты головы змейки с верхней, 
       нижней, левой или правой границами игрового поля */
    for (int i = 0; i < psnake->length - 1; ++i, pnode = pnode->front) {
        if (psnake->head->y == pnode->y && psnake->head->x == pnode->x) return -1;
    }

    /* Проверка на столкновение с миной */
    if (psnake->head->y == pmine->y && psnake->head->x == pmine->x) return -1;

  	/* Cтолкновение с едой разрешено */
    if (psnake->head->y == pfood->y && psnake->head->x == pfood->x) return 1;

    return 0;
}

void destroysnake(struct TSnake *psnake) {
    struct TSnakeNode *psnode = GetSnakeTail(psnake);
    struct TSnakeNode *ptmp = NULL;

    for (int i = 0; i < psnake->length; ++i) {
        ptmp = psnode;
        psnode = psnode->front;
        free(ptmp);
    }

    free(psnake);
    psnake = NULL;
}

