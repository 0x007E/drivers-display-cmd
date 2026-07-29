/**
 * @file text.c
 * @brief Implementation of text rendering functions for the color matrix display.
 *
 * This source file provides functions to render text on the color matrix display. It utilizes the frame buffer functions to set and clear pixels corresponding to characters.
 *
 * @author g.raf
 * @date 2026-07-28
 * @version 1.0 Release
 * @copyright
 * Copyright (c) 2026 g.raf
 * Released under the GPLv3 License. (see LICENSE in repository)
 *
 * @note This file is part of a larger embedded systems project and subject to the license specified in the repository. For updates  and the complete revision history, see the GitHub repository.
 *
 * @see https://github.com/0x007e/drivers-display-cmd "Color Matrix Display Driver GitHub Repository"
 */

#include "text.h"

static void bitmap_to_2d_array(const unsigned char *bitmap, unsigned char array[][FONT_HEIGHT])
{
    for (unsigned char x=0; x < FONT_WIDTH; x++)
    {
        for (unsigned char y=0; y < FONT_HEIGHT; y++)
        {
            array[x][y] = ((bitmap[x] >> y) & 0x01);
        }
    }
}

/**
 * @brief Return the virtual zero origin for text rendering.
 *
 * @details
 * This function returns the virtual zero origin for text rendering on the color matrix display.
 *
 * @note This function returns the virtual zero origin, which is the first pixel position on the display.
 */
GFX_Point text_zero_origin(void)
{
    return (GFX_Point){ .x = FONT_WIDTH, .y = FONT_HEIGHT };
}

/**
 * @brief Maps a character to the frame buffer at a specified point with a given color.
 *
 * @param point The start coordinates of the pixels to set.
 * @param character The character to render.
 * @param color The color to use for rendering.
 *
 * @details
 * This function maps a character to the frame buffer at the specified point with the given color.
 *
 * @note Ensure the display is initialized before calling this function.
 */
void map_character_to_frame(GFX_Point point, const char character, GFX_RGBA_Color color)
{
    if ((point.x < (FRAME_WIDTH + 2 * FONT_WIDTH)) && (point.y < (FRAME_HEIGHT + 2 * FONT_HEIGHT)))
    {
        unsigned char bitmap[FONT_WIDTH];
        unsigned char map[FONT_WIDTH][FONT_HEIGHT];

        font_get_bitmap(character, bitmap);
        bitmap_to_2d_array(bitmap, map);

        for (unsigned char y = 0; y < FONT_HEIGHT; y++)
        {
            if(((point.y + y) < FONT_HEIGHT))
            {
                continue;
            }
            else if((point.y + y) >= (FONT_HEIGHT + FRAME_HEIGHT))
            {
                break;
            }

            for (unsigned char x = 0; x < FONT_WIDTH; x++)
            {
                if(((point.x + x) < FONT_WIDTH))
                {
                    continue;
                }
                else if((point.x + x) >= (FONT_WIDTH + FRAME_WIDTH))
                {
                    break;
                }

                GFX_Point pixel_point = { .x = (point.x + x - FONT_WIDTH), .y = (point.y + y - FONT_HEIGHT)};

                if (map[x][y])
                {
                    frame_set_pixel(pixel_point, color);
                }
                else
                {
                    frame_clear_pixel(pixel_point);
                }
            }
        }
    }
}

/**
 * @brief Maps a string to the frame buffer at a specified point with a given color.
 *
 * @param point The start coordinates of the pixels to set.
 * @param text The string to render.
 * @param color The color to use for rendering.
 *
 * @details
 * This function maps a string to the frame buffer at the specified point with the given color.
 *
 * @note Ensure the display is initialized before calling this function.
 */
void map_text_to_frame(GFX_Point point, const char *text, GFX_RGBA_Color color)
{
    unsigned char text_length = strlen(text);

    if ((point.x < (FRAME_WIDTH + 2 * FONT_WIDTH)) && (point.y < (FRAME_HEIGHT + 2 * FONT_HEIGHT)))
    {
        for (unsigned char i = 0; i < text_length; i++)
        {
            GFX_Point char_point = {point.x + i * (FONT_WIDTH + 1), point.y};
            map_character_to_frame(char_point, text[i], color);
        }
    }
}