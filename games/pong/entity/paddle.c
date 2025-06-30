/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include "bl_collider.h"
#include "bl_common.h"
#include "bl_rigidbody.h"

#include "paddle.h"


/******************************************************************************
 *                                  MACROS                                    *
 ******************************************************************************/


/******************************************************************************
 *                                  ENUMS                                     *
 ******************************************************************************/


/******************************************************************************
 *                                 STRUCTS                                    *
 ******************************************************************************/


/******************************************************************************
 *                     STATIC FUNCTIONS DECLARATIONS                          *
 ******************************************************************************/

static void _do_handle_walls(bl_RigidBody* p_body, bl_fixed x_pos);
static void _check_and_apply_force(bl_RigidBody* p_body, bl_fixed force_x);


/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/


/******************************************************************************
 *                    STATIC FUNCTIONS IMPLEMENTATIONS                        *
 ******************************************************************************/

static void _do_handle_walls(bl_RigidBody* p_body, bl_fixed x_pos) {
    p_body->p_entity->pos.x = x_pos;
    p_body->vel.x = -bl_fixed_div(p_body->vel.x, BL_INT_TO_FIXED(4));
    p_body->accel.x = 0;
}

static void _check_and_apply_force(bl_RigidBody* p_body, bl_fixed force_x) {
    bl_Vec2D force = { .x = 0, .y = 0 };

    if(force_x) {
        force.x = force_x;
        if(bl_sign(force.x) != bl_sign(p_body->vel.x)) {
            force.x = bl_fixed_mul(force.x, BL_INT_TO_FIXED(2));
        }
    } else {
        force.x = -p_body->vel.x;
    }

    bl_rigidbody_apply_force(p_body, force);
}


/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

void paddle_apply_move_force(bl_RigidBody* p_body, bl_fixed force_x) {
    bl_s32 x_max = BL_INT_TO_FIXED(BL_SCREEN_WIDTH) - BL_INT_TO_FIXED(32);

    if(p_body->p_entity->pos.x < 0) {
        _do_handle_walls(p_body, 0);
    } else if(p_body->p_entity->pos.x >= x_max) {
        _do_handle_walls(p_body, x_max);
    } else {
        _check_and_apply_force(p_body, force_x);
    }
}
