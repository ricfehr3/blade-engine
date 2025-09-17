#include "bl_gba_sprite.h"
#include "bl_common.h"
#include "bl_gba_image.h"
#include "bl_image.h"
#include "bl_math.h"
#include "bl_pool.h"
#include "bl_sprite.h"
#include "tonc_memdef.h"
#include "tonc_types.h"

#define BL_MAX_SPRITES 128

static void _load_sprite(bl_Sprite* p_sprite);
static void _register_object_graphic_attribute(bl_ObjectGraphicAttribute* p_attr);

static bl_s32 _get_open_index(void);
static void _gba_sprite_render(bl_Sprite* p_sprite);
static void _gba_sprite_update(bl_Sprite* p_sprite);
static void _gba_sprite_set_position(bl_Sprite* p_sprite, bl_Vec2D position);

BL_STRUCT bl_GbaSpriteCtx {
    OBJ_ATTR* p_attribute;
} bl_GbaSpriteCtx;

BL_DEFINE_POOL_TYPE_WITH_CONTEXT(_gba_sprite, bl_Sprite, bl_GbaSpriteCtx, BL_MAX_SPRITES);

OBJ_ATTR _obj_buffer[BL_MAX_SPRITES] = {0};

static bl_u32 _attr_addr_flags = 0;

static bl_u32 _obj_offset = 0;

void bl_gba_sprite_init(void) {
    _obj_offset = 0;
    _attr_addr_flags = 0;
    oam_init(_obj_buffer, BL_MAX_SPRITES);
    bl_pool_init(&_gba_sprite_pool, BL_MAX_SPRITES);
}

bl_Sprite* bl_gba_sprite_create(bl_Vec2D offset, bl_Vec2D* p_pos, bl_ImageType image_type) {
    bl_Sprite* p_sprite = (bl_Sprite*)bl_pool_get_free_entry(&_gba_sprite_pool);

    if(!p_sprite) return BL_NULL;

    p_sprite->p_platform_data = (bl_GbaSpriteCtx*)bl_pool_get_entry_ctx(&_gba_sprite_pool, p_sprite);

    p_sprite->p_image = bl_gba_image_create(image_type);
    p_sprite->offset = offset;
    p_sprite->render = _gba_sprite_render;
    p_sprite->update = _gba_sprite_update;
    p_sprite->set_position = _gba_sprite_set_position;
    p_sprite->h_flip = bl_false;
    p_sprite->hidden = bl_false;
    p_sprite->p_pos = p_pos;

    p_sprite->set_position(p_sprite, bl_vec2d_int_to_fixed(*p_pos));
    p_sprite->render(p_sprite);

    return p_sprite;
}

void bl_gba_sprite_destroy(bl_Sprite* p_sprite) {
    bl_pool_release_entry(&_gba_sprite_pool, p_sprite);
}

void bl_gba_sprite_flip(bl_Sprite* p_sprite) {
    bl_GbaSpriteCtx* p_ctx = (bl_GbaSpriteCtx*)p_sprite->p_platform_data;

    if(p_sprite->h_flip) {
        p_ctx->p_attribute->attr1 &= ~ATTR1_HFLIP;
    } else {
        p_ctx->p_attribute->attr1 |= ATTR1_HFLIP;
    }
    p_sprite->h_flip = !p_sprite->h_flip;
}

// TODO: this doesn't need to be platform specific
void bl_gba_sprite_change_image(bl_Sprite* p_sprite, bl_ImageType image_type) {
    bl_GbaImageData* p_data = p_sprite->p_image->p_platform_data;

    _attr_addr_flags = bl_clear_bit(_attr_addr_flags, p_data->graphic_attr.palette_bank_index);
    p_data->graphic_attr.registered = bl_false;

    bl_image_destroy(p_sprite->p_image);

    p_sprite->p_image = bl_gba_image_create(image_type);

    p_sprite->render(p_sprite);
}


static void _load_sprite(bl_Sprite* p_sprite) {
    bl_GbaSpriteCtx* p_ctx = (bl_GbaSpriteCtx*)p_sprite->p_platform_data;

    bl_GbaImageData* p_data = p_sprite->p_image->p_platform_data;

	memcpy16(&pal_obj_bank[p_data->graphic_attr.palette_bank_index], p_data->palette_data.palette, p_data->palette_data.palette_len / sizeof(u16));
	memcpy32(&tile_mem[4][p_data->graphic_attr.tile_index], p_data->tiles, p_data->tiles_len / sizeof(u32));

    if(!p_ctx->p_attribute) {
        p_ctx->p_attribute = &_obj_buffer[_obj_offset];
        _obj_offset++;
    }

    obj_set_attr(
        p_ctx->p_attribute,
        ATTR0_SQUARE | ATTR0_HIDE,
        ATTR1_SIZE_32,
        ATTR2_PALBANK(p_data->graphic_attr.palette_bank_index) | p_data->graphic_attr.tile_index
    );
}

static bl_s32 _get_open_index() {
    for(bl_u32 i = 0; i < BL_MAX_SPRITES; i++) {
        bl_bool set = bl_get_bit(_attr_addr_flags, i);
        if(!set) {
            _attr_addr_flags = bl_set_bit(_attr_addr_flags, i);
            return i;
        }
    }

    return -1;
}

static void _register_object_graphic_attribute(bl_ObjectGraphicAttribute* p_attr) {
    p_attr->palette_bank_index = _get_open_index();
    p_attr->tile_index = p_attr->palette_bank_index * 16;
    p_attr->registered = bl_true;
}

static void _gba_sprite_render(bl_Sprite* p_sprite) {
    bl_ObjectGraphicAttribute* p_graphic_attr = &(((bl_GbaImageData*)(p_sprite->p_image->p_platform_data))->graphic_attr);
    if(!p_graphic_attr->registered) {
        _register_object_graphic_attribute(p_graphic_attr);
    }

    _load_sprite(p_sprite);
}

static void _gba_sprite_set_position(bl_Sprite* p_sprite, bl_Vec2D position) {
    bl_GbaSpriteCtx* p_ctx = (bl_GbaSpriteCtx*)p_sprite->p_platform_data;
    obj_set_pos(p_ctx->p_attribute, position.x, position.y);
}

static void _gba_sprite_update(bl_Sprite* p_sprite) {
    bl_GbaSpriteCtx* p_ctx = (bl_GbaSpriteCtx*)p_sprite->p_platform_data;

    _gba_sprite_set_position(p_sprite, bl_vec2d_fixed_to_int(*p_sprite->p_pos));

    if(p_sprite->hidden) {
        p_ctx->p_attribute->attr0 |= ATTR0_HIDE;
    } else {
        p_ctx->p_attribute->attr0 &= ~ATTR0_HIDE;
    }
}

void bl_gba_sprite_update(void) {
    bl_PoolIterator it = bl_pool_iterator_init(&_gba_sprite_pool);
    void* p_entry;

    while ((p_entry = bl_pool_iterator_next(&it))) {
        bl_Sprite* p_sprite = (bl_Sprite*)p_entry;
        p_sprite->update(p_sprite);
    }

    oam_copy(oam_mem, _obj_buffer, BL_MAX_SPRITES);
}
