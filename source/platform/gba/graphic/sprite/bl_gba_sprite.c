#include "bl_gba_sprite.h"
#include "bl_gba.h"
#include "bl_gba_image.h"

static void _load_sprite(bl_SpritePtr p_sprite);
static void _register_object_graphic_attribute(bl_ObjectGraphicAttribute* p_attr);

static void _gba_sprite_render(bl_SpritePtr p_sprite);
static void _gba_sprite_update(bl_SpritePtr p_sprite);
static void _gba_sprite_set_position(bl_SpritePtr p_sprite, bl_Vec2D position);

typedef struct {
    bl_Sprite sprite;
    bl_bool in_use;
    OBJ_ATTR* attribute;
} bl_GbaSpritePoolEntry;

static bl_GbaSpritePoolEntry _gba_sprite_pool[MAX_SPRITES];

OBJ_ATTR _obj_buffer[128] = {0};

static u32 _index_tracker = 0;
static u32 _obj_offset = 0;

void bl_gba_sprite_init(void) {
    _obj_offset = 0;
    _index_tracker = 0;
    oam_init(_obj_buffer, 128);
}

void bl_sprite_run(void) {
    oam_copy(oam_mem, _obj_buffer, 128);
}

bl_Sprite* bl_gba_sprite_create(bl_Vec2D pos, bl_ImageType image_type) {
    for (int i = 0; i < MAX_SPRITES; i++) {
        if (!_gba_sprite_pool[i].in_use) {
            _gba_sprite_pool[i].sprite.p_platform_data = &_gba_sprite_pool[i].attribute;
            _gba_sprite_pool[i].sprite.p_image = bl_gba_image_create(image_type);
            _gba_sprite_pool[i].sprite.pos = pos;
            _gba_sprite_pool[i].sprite.render = _gba_sprite_render;
            _gba_sprite_pool[i].sprite.update = _gba_sprite_update;
            _gba_sprite_pool[i].sprite.set_position = _gba_sprite_set_position;

            _gba_sprite_pool[i].in_use = bl_true;

            _gba_sprite_pool[i].sprite.set_position(&_gba_sprite_pool[i].sprite, pos);

            return &_gba_sprite_pool[i].sprite;
        }
    }
    return BL_NULL;
}

void bl_gba_sprite_destroy(bl_Sprite* p_sprite) {
    for (int i = 0; i < MAX_SPRITES; i++) {
        if (_gba_sprite_pool[i].in_use && &_gba_sprite_pool[i].sprite == p_sprite) {
            _gba_sprite_pool[i].in_use = false;
            break;
        }
    }
}

static void _load_sprite(bl_SpritePtr p_sprite) {
    *(OBJ_ATTR**)p_sprite->p_platform_data = &_obj_buffer[_obj_offset];
    bl_GbaImageData* p_data = p_sprite->p_image->p_platform_data;

	memcpy16(&pal_obj_bank[p_data->graphic_attr.palette_bank_index], p_data->palette, p_data->palette_len / sizeof(u16));
	memcpy32(&tile_mem[4][p_data->graphic_attr.tile_index], p_data->tiles, p_data->tiles_len / sizeof(u32));

	obj_set_attr(
        *(OBJ_ATTR**)p_sprite->p_platform_data = &_obj_buffer[_obj_offset],
		ATTR0_SQUARE,
		ATTR1_SIZE_32,
		ATTR2_PALBANK(p_data->graphic_attr.palette_bank_index) | p_data->graphic_attr.tile_index
    );

    _obj_offset++;
}

static void _register_object_graphic_attribute(bl_ObjectGraphicAttribute* p_attr) {
    p_attr->palette_bank_index = _index_tracker++;
    p_attr->tile_index = _index_tracker * 64;
    p_attr->registered = true;
}

static void _gba_sprite_render(bl_SpritePtr p_sprite) {
    bl_ObjectGraphicAttribute* p_graphic_attr = &(((bl_GbaImageData*)(p_sprite->p_image->p_platform_data))->graphic_attr);
    if(!p_graphic_attr->registered) {
        _register_object_graphic_attribute(p_graphic_attr);
    }
    _load_sprite(p_sprite);
}

static void _gba_sprite_update(bl_SpritePtr p_sprite) {}

static void _gba_sprite_set_position(bl_SpritePtr p_sprite, bl_Vec2D position) {
    obj_set_pos(*(OBJ_ATTR**)p_sprite->p_platform_data, position.x, position.y);
}

// TODO, there's like 3 positions lol. this one wont even work bcuz it's going
// to be a different sprite every time even if it's the same on cuz like, you
// can't set the position like that. THIS should be screen pos tho
