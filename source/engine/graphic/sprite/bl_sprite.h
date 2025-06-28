/**
 * @file bl_sprite.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief Blade game engine sprite file
 */

#ifndef _BL_SPRITE_H_
#define _BL_SPRITE_H_

#include "bl_math.h"
#include "bl_image.h"

typedef struct bl_Sprite bl_Sprite;

/**
 * @brief Generic sprite struct/interface
 *
 * Sprite struct for displaying and positioning
 *
 * This interface abstracts the platform specific implementation of managing
 * the sprites resources.
 */
typedef struct bl_Sprite {
    // TODO: make this an offset and use the entity position instead.
    /** Positition of sprite, not onscreen but in pretend space. Fixed Point */
    bl_Vec2D offset;

    /** Width and Height dimensions of sprite (should this be a vector too?) */
    bl_s32 width, height;

    /** Pointer to image for sprite */
    bl_Image* p_image;

    /** Opaque pointer to platform specific data */
    void* p_platform_data;

    /** Current state of horizontal flip */
    bl_bool h_flip;

    /** Is the sprite hidden */
    bl_bool hidden;

    bl_Vec2D* p_pos;

    /**
     * @brief Callback for render implementation
     * @param[in] Pointer to sprite to render, should be the struct it is in
     */
    void (*render)(bl_Sprite* p_sprite);

    /**
     * @brief Callback for frame update implementation
     * @param[in] Pointer to sprite to render, should be the struct it is in
     */
    void (*update)(bl_Sprite* p_sprite);

    /**
     * @brief Callback for setting screen position implementation
     * @param[in] p_sprite: Pointer to sprite to render, should be the struct it is in
     * @param[in] pos: Position on screen to move sprite too
     */
    void (*set_position)(bl_Sprite* p_sprite, bl_Vec2D pos);
} bl_Sprite;

/**
 * @brief Create a sprite and get a pointer to it
 * @param[in] pos: Screen position to create sprite at
 * @param[in] image_type: Enum value of the sprite image
 *
 * @return Pointer to newly created sprite
 */
bl_Sprite* bl_sprite_create(bl_Vec2D offset, bl_Vec2D* p_pos, bl_ImageType image_type);

/**
 * @brief Destroy sprite
 * @param[in] p_sprite: Valid pointer to sprite to be destroyed
 */
void bl_sprite_destroy(bl_Sprite* p_sprite);

/**
 * @brief Flip sprite
 * @param[in] p_sprite: Valid pointer to sprite to be flipped
 */
void bl_sprite_flip(bl_Sprite* p_sprite);

/**
 * @brief Set sprite image
 * @param[in] p_sprite: Valid pointer to sprite.
 */
void bl_sprite_change_image(bl_Sprite* p_sprite, bl_ImageType image_type);

/**
 * @brief Initialize sprite subsystem
 */
void bl_sprite_init(void);

/**
 * @brief Per frame update of sprite subsystem
 */
void bl_sprite_run(void);

#endif // _BL_SPRITE_H_
