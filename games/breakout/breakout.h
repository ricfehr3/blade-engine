#ifndef _BREAKOUT_H_
#define _BREAKOUT_H_

#include "bl_common.h"

#include "aesthetic.h"
#include "chris.h"
#include "demon.h"
#include "player_block.h"
#include "smile_ball.h"

#define BL_SPRITE_IMAGE_LIST          \
    X(DEMON, demon)                   \
    X(PLAYER_BLOCK, player_block)     \
    X(SMILE_BALL, smile_ball)

#define BL_MAPPED_IMAGE_LIST          \
    X(AESTHETIC, aesthetic)           \
    X(CHRIS, chris)

typedef enum {
    COLLIDER_ENEMY,
    COLLIDER_PLAYER,
    COLLIDER_BALL,
} EntityColliderType;

// X(id, name)

typedef struct {
    bl_bool game_over;
    bl_bool win;
} BreakoutGameState;

BreakoutGameState* get_breakout_game_state(void);

#endif // _BREAKOUT_H_
