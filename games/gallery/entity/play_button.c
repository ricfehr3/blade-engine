#include "play_button.h"
#include "bl_common.h"
#include "bl_game_state.h"
#include "button_generic.h"

#define PLAY_BUTTON_X BL_INT_TO_FIXED(10)
#define PLAY_BUTTON_Y BL_INT_TO_FIXED(15)

static GenericButtonInfo _play_button_info;
static const bl_fixed _play_button_speed = BL_FIXED_SCALE_FACTOR * 2;
static const bl_u32 _play_button_distance_px = 5;

static void _play_button_init_callback(bl_Entity* p_entity);
static void _play_button_frame_update_callback(bl_Entity* p_entity);

static void _play_button_init_callback(bl_Entity* p_entity) {
    bl_Vec2D button_origin = bl_vec2d_create(PLAY_BUTTON_X, PLAY_BUTTON_Y);
    _play_button_info = button_generic_init(p_entity,
                                            button_origin,
                                            BL_IMAGE_PLAY_BUTTON,
                                            _play_button_speed,
                                            _play_button_distance_px);
}

static void _play_button_frame_update_callback(bl_Entity* p_entity) {
    button_generic_frame_update(&_play_button_info);
}

static void _play_button_destroy_callback(bl_Entity* p_entity) {
    button_generic_destroy(_play_button_info);
}

static void _play_button_get_info(void* p_context) {
    BL_MEMCPY(p_context, &_play_button_info, sizeof(GenericButtonInfo));
    //p_context = &_play_button_get_info;
}

static void _play_button_select(void* p_context) {
    galleryGamestate* p_gs = getGameState();
    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->intro);
}

static bl_FunctionPointer _p_fncts[PLAY_BUTTON_FPTR_MAX] = {
    _play_button_get_info,
    _play_button_select,
};

static bl_EntityInfo _play_button_callback_info = {
    .init_cb = _play_button_init_callback,
    .frame_update_cb = _play_button_frame_update_callback,
    .destroy_cb = _play_button_destroy_callback,
    .p_functions = _p_fncts,
};

bl_EntityInfo get_play_button_entity(void) {
    return _play_button_callback_info;
}
