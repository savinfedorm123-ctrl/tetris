#include <stdlib.h>
#include "game.h"
#include "field.h"
#include "piece.h"

static void spawn_random_piece(game_t *g)
{
    int type = rand() % PIECE_TYPES;
    piece_spawn(&g->current, type);
}

void game_init(game_t *g)
{
    field_init(g);
    g->score = 0;
    g->game_over = 0;
    spawn_random_piece(g);
}

int game_try_move(game_t *g, int dx, int dy, int drotation)
{
    piece_t backup = g->current;

    g->current.x += dx;
    g->current.y += dy;
    g->current.rotation = (g->current.rotation + drotation + PIECE_ROTATIONS)
                          % PIECE_ROTATIONS;
    
    if(field_check_collision(g, &g->current)){
        g->current = backup;
        return 0;
    }
    return 1;
}

static void lock_and_spawn_next(game_t *g)
{
    int lines;

    field_lock_piece(g);
    lines = field_clear_lines(g);
    if(lines>0){
        g->score += lines * 100;
    }

    spawn_random_piece(g);
    if(field_check_collision(g, &g->current)){
        g->game_over = 1;
    }
}

void game_tick(game_t *g)
{
    if(g->game_over){
        return;
    }

    if(!game_try_move(g, 0, 1, 0)){
        lock_and_spawn_next(g);
    }
}

void game_hard_drop(game_t *g)
{
    if(g->game_over){
        return;
    }

    while(game_try_move(g, 0, 1, 0)){
        ;
    }
    lock_and_spawn_next(g);
}