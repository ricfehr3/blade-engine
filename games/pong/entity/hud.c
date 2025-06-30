/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include BL_PLATFORM_HEADER_FILE

#include "bl_entity.h"
#include "bl_event.h"

#include "hud.h"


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

static void _score_increment_event_handler(const bl_Event* p_event);
static void _hud_init_callback(bl_Entity* p_entity);
static void _hud_frame_update_callback(bl_Entity* p_entity);
static void _hud_destroy_callback(bl_Entity* p_entity);


/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/

static bl_u32 _score_player;
static bl_u32 _score_enemy;


/******************************************************************************
 *                    STATIC FUNCTIONS IMPLEMENTATIONS                        *
 ******************************************************************************/

static void _score_increment_event_handler(const bl_Event* p_event) {
    if(p_event->param2.boolean) {
        _score_player += p_event->param1.integer;
    } else {
        _score_enemy += p_event->param1.integer;
    }

    bl_erase_screen();
    static const bl_u32 max_score = 5;

    if(_score_player == max_score || _score_enemy == max_score) {
        bl_Event event_game_over = {
            .param1.boolean = _score_player > _score_enemy,
            .type = BL_EVENT_TYPE_GAME_OVER,
        };
        bl_push_event(event_game_over);
        _score_player = 0;
        _score_enemy = 0;
    } else {
        bl_printf("#{P:4,48}Enemy: %02u", _score_enemy);
        bl_printf("#{P:4,80}Player: %02u", _score_player);
    }
}

static void _hud_init_callback(bl_Entity* p_entity) {
	bl_printf("#{P:4,48}Enemy: %02u", _score_enemy);
	bl_printf("#{P:4,80}Player: %02u", _score_player);
    bl_register_event_handler(BL_EVENT_TYPE_INCREASE_SCORE, _score_increment_event_handler);
}

static void _hud_frame_update_callback(bl_Entity* p_entity) {
}

static void _hud_destroy_callback(bl_Entity* p_entity) {
    bl_erase_screen();
}


/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

bl_EntityVTable get_hud_entity_callbacks(void) {
    static const  bl_EntityVTable hud_callback_info = {
        .init_cb = _hud_init_callback,
        .frame_update_cb = _hud_frame_update_callback,
        .destroy_cb = _hud_destroy_callback,
    };

    return hud_callback_info;
}
