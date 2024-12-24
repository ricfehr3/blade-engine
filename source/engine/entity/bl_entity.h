/**
 * @file bl_entity.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief This file contains the definitions and interfaces for
 * blade engine entities
 */

#ifndef _BL_ENTITY_H_
#define _BL_ENTITY_H_

#include "bl_common.h"
#include "bl_math.h"
#include "bl_graphic.h"
#include "bl_sprite.h"

/**
 * @brief Max number of active/tracked entities
 */
#define BL_MAX_ACTIVE_ENTITIES 32

#ifndef BL_ENTITY_LIST
#warning "BL_ENTITY_LIST is not defined! If you don't know what that means you're probably doing something wrong!"
#endif

/**
 * @def BL_ENTITY_LIST X(uppercase_name, lowercase_name)
 * @brief An X macro to generate the BL_ENTITY_LIST.
 * The arguments are the uppercase and lowercase name
 * of the entity. It's just easier than statically switching
 * cases, though combersome. The uppercase portion is used
 * to fill the enum names in bl_EntityType. The lowercase
 * portion is used to map associated callback functions
 * to the enum type.
 *     Example Usage"
 *          #define BL_ENTITY_LIST \
 *              X(PLAYER, player)
 *
 *     Where <b>bl_EntityType</b> gets an entry:
 *         - BL_ENTITY_PLAYER
 *     And the following callbacks must be defined:
 *         - `void player_init_callback(bl_Entity* entity);`
 *         - `void player_frame_update_callback(bl_Entity* entity);`
 *         - `void player_destroy_callback(bl_Entity* entity);`
 * @param[in] uppercase_name
 * @param[in] lowercase_name
 */

/**
 * @enum bl_EntityType
 * @brief List of entities.
 *
 * This enum contains a list of entities. By default only
 * one entity is defined, "BL_ENTITY_EMPTY". Other entities
 * are game specific and need to be set with the X macro
 * <b>BL_ENTITIY_LIST</b>
 */
typedef enum {
    #ifdef BL_ENTITY_LIST
    #define X(name, x) BL_ENTITY_##name ,
    BL_ENTITY_LIST
    #undef X
    #endif
    BL_ENTITY_EMPTY,
    BL_ENTITY_TYPES_MAX,
} bl_EntityType;

typedef struct bl_Entity bl_Entity;

typedef void (*bl_EntityCallback)(bl_Entity* sprite_entity);
typedef bl_EntityCallback bl_InitEntityCallback;
typedef bl_EntityCallback bl_FrameEntityCallback;
typedef bl_EntityCallback bl_DestroyEntityCallback;

BL_STRUCT {
    bl_InitEntityCallback init_cb;
    bl_FrameEntityCallback frame_update_cb;
    bl_DestroyEntityCallback destroy_cb;
} bl_EntityCallbacks;

BL_STRUCT bl_Entity {
    bl_EntityCallbacks callbacks;
    bl_EntityType type;

    bl_SpriteType sprite_type;

    bl_Vec2D screen_pos;
    bl_Vec2D world_pos;

    bl_bool visible;
} bl_Entity;

void bl_load_entity(bl_EntityType type);
void bl_entity_frame(void);

#endif /* _ENTITY_H_ */
