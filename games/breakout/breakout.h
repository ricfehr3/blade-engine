#ifndef _BREAKOUT_H_
#define _BREAKOUT_H_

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

#endif // _BREAKOUT_H_
