#ifndef _PONG_H_
#define _PONG_H_

#include "bl_common.h"
#include "bl_level.h"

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
    X(AESTHETIC, aesthetic, 4 )       \
    X(CHRIS, chris, 4 )

typedef enum {
    COLLIDER_ENEMY,
    COLLIDER_PLAYER,
    COLLIDER_BALL,
} EntityColliderType;

// X(id, name)

typedef struct {
    bl_bool game_over;
    bl_bool win;
    bl_level lvl_play;
    bl_level lvl_gameover;
} PongGameState;

PongGameState* get_pong_game_state(void);

#endif // _PONG_H_
