#include "options_button.h"
#include "button_generic.h"
#include "bl_game_state.h"

#define OPTIONS_BUTTON_X BL_INT_TO_FIXED(80)
#define OPTIONS_BUTTON_Y BL_INT_TO_FIXED(55)

static GenericButtonInfo _options_button_info;
static const bl_fixed _options_button_speed = (BL_FIXED_SCALE_FACTOR * 3) / 2;
static const bl_u32 _options_button_distance_px = 3;

static void _options_button_init_callback(bl_Entity* p_entity);
static void _options_button_frame_update_callback(bl_Entity* p_entity);

static void _options_button_init_callback(bl_Entity* p_entity) {
    bl_Vec2D button_origin = bl_vec2d_create(OPTIONS_BUTTON_X, OPTIONS_BUTTON_Y);
    _options_button_info = button_generic_init(p_entity,
                                               button_origin,
                                               BL_IMAGE_OPTIONS_BUTTON,
                                               _options_button_speed,
                                               _options_button_distance_px);
}

static void _options_button_frame_update_callback(bl_Entity* p_entity) {
    button_generic_frame_update(&_options_button_info);
}

static void _options_button_destroy_callback(bl_Entity* p_entity) {
    button_generic_destroy(_options_button_info);
}

static void _options_button_get_info(void* p_context) {
    BL_MEMCPY(p_context, &_options_button_info, sizeof(GenericButtonInfo));
    //p_context = &_play_button_get_info;
}

static void _options_button_select(void* p_context) {
    galleryGamestate* p_gs = getGameState();
    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->options);
}

static bl_FunctionPointer _p_fncts[OPTIONS_BUTTON_FPTR_MAX] = {
    _options_button_get_info,
    _options_button_select,
};

static bl_EntityInfo _options_button_callback_info = {
    .init_cb = _options_button_init_callback,
    .frame_update_cb = _options_button_frame_update_callback,
    .destroy_cb = _options_button_destroy_callback,
    .p_functions = _p_fncts,
};

bl_EntityInfo get_options_button_entity(void) {
    return _options_button_callback_info;
}
