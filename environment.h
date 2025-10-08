#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "types.h"

struct TSnake *initsnake();
struct TSnakeNode *newsnakenode(struct TSnakeNode **ppsnode, int y, int x);
void movesnake(struct TSnake *psnake);
void snakegrowup(struct TFood *pfood, struct TSnake *psnake);
TBool checkfood(struct TFood *pfood, struct TSnake *psnake);
//TBool checkmine(struct Mine *pmine, struct TSnake *psnake);
int checksnake(struct TFood *pfood, struct TSnake *psnake, struct Mine *pmine);
void destroysnake(struct TSnake *psnake);

#endif
