#include "question_button.h"
#include "bl_common.h"
#include "bl_game_state.h"
#include "button_generic.h"

#define QUESTION_BUTTON_X BL_INT_TO_FIXED(35)
#define QUESTION_BUTTON_Y BL_INT_TO_FIXED(100)

static GenericButtonInfo _question_button_info;
static const bl_fixed _question_button_speed = BL_FIXED_SCALE_FACTOR * 3;
static const bl_u32 _question_button_distance_px = 10;

static void _question_button_init_callback(bl_Entity* p_entity);
static void _question_button_frame_update_callback(bl_Entity* p_entity);

static void _question_button_init_callback(bl_Entity* p_entity) {
    bl_Vec2D button_origin = bl_vec2d_create(QUESTION_BUTTON_X, QUESTION_BUTTON_Y);
    _question_button_info = button_generic_init(p_entity,
                                                button_origin,
                                                BL_IMAGE_QUESTION_BUTTON,
                                                _question_button_speed,
                                                _question_button_distance_px);
}

static void _question_button_frame_update_callback(bl_Entity* p_entity) {
    button_generic_frame_update(&_question_button_info);
}

static void _question_button_destroy_callback(bl_Entity* p_entity) {
    button_generic_destroy(_question_button_info);
}

static void _question_button_get_info(void* p_context) {
    BL_MEMCPY(p_context, &_question_button_info, sizeof(GenericButtonInfo));
    //p_context = &_play_button_get_info;
}

static void _question_button_select(void* p_context) {
    galleryGamestate* p_gs = getGameState();
    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->about);
}

static bl_FunctionPointer _p_fncts[QUESTION_BUTTON_FPTR_MAX] = {
    _question_button_get_info,
    _question_button_select,
};
static bl_EntityInfo _question_button_callback_info = {
    .init_cb = _question_button_init_callback,
    .frame_update_cb = _question_button_frame_update_callback,
    .destroy_cb = _question_button_destroy_callback,
    .p_functions = _p_fncts,
};

bl_EntityInfo get_question_button_entity(void) {
    return _question_button_callback_info;
}
