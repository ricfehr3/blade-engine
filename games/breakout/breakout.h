#ifndef _BREAKOUT_H_
#define _BREAKOUT_H_

#include "demon.h"
#include "aesthetic.h"

#define BL_SPRITE_IMAGE_LIST          \
    X(DEMON, demon)

#define BL_MAPPED_IMAGE_LIST          \
    X(AESTHETIC, aesthetic)

typedef enum {
    COLLIDER_ENEMY,
    COLLIDER_PLAYER,
} EntityColliderType;

// X(id, name)

#endif // _BREAKOUT_H_
