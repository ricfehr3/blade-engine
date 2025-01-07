#include "breakout.h"
#include "hud.h"

#include "bl_event.h"

// TODO: make a bl_text, but just using tonc for now.

#include "tonc.h"

static void _init_text(void) {
    REG_DISPCNT |= DCNT_BG1;
    //REG_DISPCNT &= ~DCNT_BG0;

	tte_init_chr4c(1, 			// BG 1
		BG_CBB(1)|BG_SBB(30),	// Charblock 1; screenblock 30
		0xF000,				// Screen-entry offset
		bytes2word(1,2,0,0),	// Color attributes.
		CLR_YELLOW,    	    // Yellow text
		&verdana9Font,			// Verdana 9 font
		NULL					// Use default chr4 renderer
		);
}

static void _hud_init_callback(bl_Entity* p_entity);
static void _hud_frame_update_callback(bl_Entity* p_entity);
static void _hud_destroy_callback(bl_Entity* p_entity);
static void _score_increment_event_handler(const bl_Event* p_event);

static bl_EntityCallbackInfo _hud_callback_info = {
    .init_cb = _hud_init_callback,
    .frame_update_cb = _hud_frame_update_callback,
    .destroy_cb = _hud_destroy_callback,
};

static bl_u32 _score_player;
static bl_u32 _score_enemy;
static void _score_increment_event_handler(const bl_Event* p_event) {
    if(p_event->param2.boolean) {
        _score_player += p_event->param1.integer;
    } else {
        _score_enemy += p_event->param1.integer;
    }

    tte_erase_screen();
    static const bl_u32 max_score = 1;

    if(_score_player == max_score || _score_enemy == max_score) {
        static bl_u32 level = 1;
        bl_Event event_game_over = {
            .param1.boolean = _score_player > _score_enemy,
            .type = BL_EVENT_TYPE_GAME_OVER,
        };
        bl_push_event(event_game_over);
        _score_player = 0;
        _score_enemy = 0;
    } else {
        tte_printf("#{P:4,48}Enemy: %02u", _score_enemy);
        tte_printf("#{P:4,80}Player: %02u", _score_player);
    }
}

static void _hud_init_callback(bl_Entity* p_entity) {
    _init_text();
	tte_init_con();
	tte_printf("#{P:4,48}Enemy: %02u", _score_enemy);
	tte_printf("#{P:4,80}Player: %02u", _score_player);
    bl_register_event_handler(BL_EVENT_TYPE_INCREASE_SCORE, _score_increment_event_handler);
}

static void _hud_frame_update_callback(bl_Entity* p_entity) {
}

static void _hud_destroy_callback(bl_Entity* p_entity) {
    tte_erase_screen();
}

bl_EntityCallbackInfoPtr get_hud_entity_callbacks(void) {
    return &_hud_callback_info;
}
