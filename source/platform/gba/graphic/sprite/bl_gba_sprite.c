#include "bl_gba_sprite.h"
#include "bl_common.h"
#include "bl_gba.h"
#include "bl_gba_image.h"
#include "bl_image.h"
#include "bl_math.h"
#include "bl_sprite.h"
#include "tonc_memdef.h"
#include "tonc_types.h"

static void _load_sprite(bl_Sprite* p_sprite);
static void _register_object_graphic_attribute(bl_ObjectGraphicAttribute* p_attr);

static bl_s32 _get_open_index(void);
static void _gba_sprite_render(bl_Sprite* p_sprite);
static void _gba_sprite_update(bl_Sprite* p_sprite);
static void _gba_sprite_set_position(bl_Sprite* p_sprite, bl_Vec2D position);

BL_STRUCT bl_GbaSpritePoolEntry {
    bl_Sprite sprite;
    bl_bool in_use;
    OBJ_ATTR* p_attribute;
} bl_GbaSpritePoolEntry;

static bl_GbaSpritePoolEntry _gba_sprite_pool[MAX_SPRITES];

OBJ_ATTR _obj_buffer[128] = {0};

//static u32 _index_tracker = 0;
static bl_u32 _indices = 0;

static u32 _obj_offset = 0;

void bl_gba_sprite_init(void) {
    _obj_offset = 0;
    //_index_tracker = 0;
    _indices = 0;
    oam_init(_obj_buffer, 128);
    for (int i = 0; i < MAX_SPRITES; i++) {
        bl_gba_sprite_destroy(&_gba_sprite_pool[i].sprite);
        _gba_sprite_pool[i].in_use = bl_false;
        _gba_sprite_pool[i].p_attribute = BL_NULL;
    }
}

bl_Sprite* bl_gba_sprite_create(bl_Vec2D offset, bl_Vec2D* p_pos, bl_ImageType image_type) {
    for (int i = 0; i < MAX_SPRITES; i++) {
        if (!_gba_sprite_pool[i].in_use) {
            bl_GbaSpritePoolEntry* p_gba_sprite = &_gba_sprite_pool[i];
            p_gba_sprite->sprite.p_platform_data = p_gba_sprite;
            p_gba_sprite->sprite.p_image = bl_gba_image_create(image_type);
            p_gba_sprite->sprite.offset = offset;
            p_gba_sprite->sprite.render = _gba_sprite_render;
            p_gba_sprite->sprite.update = _gba_sprite_update;
            p_gba_sprite->sprite.set_position = _gba_sprite_set_position;
            p_gba_sprite->sprite.h_flip = bl_false;
            p_gba_sprite->sprite.hidden = bl_false;
            p_gba_sprite->sprite.p_pos = p_pos;

            p_gba_sprite->in_use = bl_true;

            p_gba_sprite->sprite.set_position(&p_gba_sprite->sprite, bl_vec2d_int_to_fixed(*p_pos));

            p_gba_sprite->sprite.render(&p_gba_sprite->sprite);

            return &p_gba_sprite->sprite;
        }
    }

    return BL_NULL;
}

void bl_gba_sprite_destroy(bl_Sprite* p_sprite) {
    for (int i = 0; i < MAX_SPRITES; i++) {
        //if (_gba_sprite_pool[i].in_use && &_gba_sprite_pool[i].sprite == p_sprite) {
        if (_gba_sprite_pool[i].in_use && &_gba_sprite_pool[i].sprite == p_sprite) {
            bl_Sprite* p_sprite = &_gba_sprite_pool[i].sprite;
            bl_GbaImageData* p_data = p_sprite->p_image->p_platform_data;
            //bl_GbaSpritePoolEntry* p_entry = (bl_GbaSpritePoolEntry*)p_sprite->p_platform_data;

            _indices = bl_clear_bit(_indices, p_data->graphic_attr.palette_bank_index);

            //obj_hide(p_entry->p_attribute);

            memset32(&tile_mem[4][p_data->graphic_attr.tile_index], 0, p_data->tiles_len / sizeof(u32));

            _gba_sprite_pool[i].in_use = bl_false;
            //_gba_sprite_pool[i].p_attribute = BL_NULL;

            //p_sprite->p_image->img_unload(p_sprite->p_image);
            bl_image_destroy(p_sprite->p_image);

            p_sprite->p_image = BL_NULL;

            //break;
            return;
        }
    }
}

void bl_gba_sprite_flip(bl_Sprite* p_sprite) {
    bl_GbaSpritePoolEntry* p_entry = (bl_GbaSpritePoolEntry*)p_sprite->p_platform_data;

    if(p_sprite->h_flip) {
        p_entry->p_attribute->attr1 &= ~ATTR1_HFLIP;
    } else {
        p_entry->p_attribute->attr1 |= ATTR1_HFLIP;
    }
    p_sprite->h_flip = !p_sprite->h_flip;
}

// TODO: this doesn't need to be platform specific
void bl_gba_sprite_change_image(bl_Sprite* p_sprite, bl_ImageType image_type) {
    bl_GbaImageData* p_data = p_sprite->p_image->p_platform_data;

    _indices = bl_clear_bit(_indices, p_data->graphic_attr.palette_bank_index);
    p_data->graphic_attr.registered = bl_false;

    bl_image_destroy(p_sprite->p_image);

    p_sprite->p_image = bl_gba_image_create(image_type);

    p_sprite->render(p_sprite);
}


static void _load_sprite(bl_Sprite* p_sprite) {
    bl_GbaSpritePoolEntry* p_entry = (bl_GbaSpritePoolEntry*)p_sprite->p_platform_data;

    bl_GbaImageData* p_data = p_sprite->p_image->p_platform_data;

	memcpy16(&pal_obj_bank[p_data->graphic_attr.palette_bank_index], p_data->palette_data.palette, p_data->palette_data.palette_len / sizeof(u16));
	memcpy32(&tile_mem[4][p_data->graphic_attr.tile_index], p_data->tiles, p_data->tiles_len / sizeof(u32));

    if(!p_entry->p_attribute) {
        //p_entry->p_attribute = &_obj_buffer[p_data->graphic_attr.palette_bank_index];
        p_entry->p_attribute = &_obj_buffer[_obj_offset];
        _obj_offset++;
    }

    obj_set_attr(
        p_entry->p_attribute,
        ATTR0_SQUARE | ATTR0_HIDE,
        ATTR1_SIZE_32,
        ATTR2_PALBANK(p_data->graphic_attr.palette_bank_index) | p_data->graphic_attr.tile_index
    );

    // This is updated in the sprite update loop, but
    // unfortunately that is just a bit too late and you
    // get one frame jump on image changes. This is here to prevent that
    //
    // THIS DONT WORK OR WHAT LMAO?
    //
    //_gba_sprite_set_position(p_sprite, p_sprite->pos);
}

static bl_s32 _get_open_index() {
    for(bl_u32 i = 0; i < MAX_SPRITES; i++) {
        bl_bool set = bl_get_bit(_indices, i);
        if(!set) {
            _indices = bl_set_bit(_indices, i);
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
    bl_GbaSpritePoolEntry* p_entry = (bl_GbaSpritePoolEntry*)p_sprite->p_platform_data;
    obj_set_pos(p_entry->p_attribute, position.x, position.y);
}

static void _gba_sprite_update(bl_Sprite* p_sprite) {
    //_gba_sprite_set_position(p_sprite, *p_sprite->p_pos);
    _gba_sprite_set_position(p_sprite, bl_vec2d_fixed_to_int(*p_sprite->p_pos));

    bl_GbaSpritePoolEntry* p_entry = (bl_GbaSpritePoolEntry*)p_sprite->p_platform_data;
    if(p_sprite->hidden) {
        p_entry->p_attribute->attr0 |= ATTR0_HIDE;
    } else {
        p_entry->p_attribute->attr0 &= ~ATTR0_HIDE;
    }
}

void bl_gba_sprite_update(void) {
    for (int i = 0; i < MAX_SPRITES; i++) {
        if (_gba_sprite_pool[i].in_use) {
            _gba_sprite_pool[i].sprite.update(&_gba_sprite_pool[i].sprite);
        }
    }

    oam_copy(oam_mem, _obj_buffer, 128);
}
