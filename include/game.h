#ifndef GAME_H
#define GAME_H

#include "tetris.h"

void game_init(game_t *g);
int game_try_move(game_t *g, int dx, int dy, int drotation);
void game_tick(game_t *g);
void game_hard_drop(game_t *g);

#endif
