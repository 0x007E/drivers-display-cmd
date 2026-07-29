/**
 * @file frame.c
 * @brief Implementation of color matrix display functions using drivers-led-apa102 interface.
 *
 * This source file provides functions to initialize and control color matrix display(s) with addressable APA102 LEDs, including data per display and frame transmission. It utilizes the APA102 LED driver interface for SPI communication and color control.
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

#include "frame.h"

static GFX_RGBA_Color cmd_framebuffer[((FRAME_WIDTH * FRAME_HEIGHT)/(COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS * COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS))][COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS][COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS];

/**
 * @brief Initialize the color matrix display interface.
 *
 * @details
 * This function initializes the color matrix display frame interface. It prepares the display for subsequent frame transmissions.
 *
 * @note This function must be called before any other display operations. It assumes the color matrix display configurations are correctly defined.
 */
void frame_init(void)
{
    color_matrix_display_init();
}

/**
 * @brief Clear the data cmd_framebuffer.
 *
 * @details
 * This function clears all entries in the data cmd_framebuffer, setting them to a default state.
 *
 * @note Ensure the display is initialized before calling this function.
 */
void frame_clear(void)
{
    memset(cmd_framebuffer, 0, sizeof(cmd_framebuffer));
}

/**
 * @brief Clears a specific pixel in the data cmd_framebuffer.
 *
 * @param point The coordinates of the pixel to clear.
 *
 * @details
 * This function clears a specific pixel in the data cmd_framebuffer, setting it to a default state.
 *
 * @note Ensure the display is initialized before calling this function.
 */
void frame_clear_pixel(GFX_Point point)
{
    if ((point.x < FRAME_WIDTH) && (point.y < FRAME_HEIGHT))
    {
        unsigned char display = ((point.y/COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS) * (FRAME_WIDTH/COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS) + (point.x/COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS));

        unsigned char x = point.x - ((point.x/COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS) * COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS);
        unsigned char y = point.y - ((point.y/COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS) * COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS);

        cmd_framebuffer[display][x][y] = (GFX_RGBA_Color){0, 0, 0, 0};
    }
}

/**
 * @brief Sets a specific pixel in the data cmd_framebuffer.
 *
 * @param point The coordinates of the pixel to set.
 * @param color The color to set the pixel to.
 *
 * @details
 * This function sets a specific pixel in the data cmd_framebuffer, setting it to the specified color.
 *
 * @note Ensure the display is initialized before calling this function.
 */
void frame_set_pixel(GFX_Point point, GFX_RGBA_Color color)
{
    if ((point.x < FRAME_WIDTH) && (point.y < FRAME_HEIGHT))
    {
        unsigned char display = ((point.y/COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS) * (FRAME_WIDTH/COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS) + (point.x/COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS));

        unsigned char x = point.x - ((point.x/COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS) * COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS);
        unsigned char y = point.y - ((point.y/COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS) * COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS);

        cmd_framebuffer[display][x][y] = color;
    }
}

/**
 * @brief Sets a specific 2D array in the data cmd_framebuffer.
 *
 * @param point The coordinates of the start pixel to set.
 * @param size The size of the pixel array to set.
 * @param color The color to set the pixels to.
 * @param map A 2D array representing which pixels to set (1 for set, 0 for clear).
 *
 * @details
 * This function sets a specific 2D array in the data cmd_framebuffer, setting the specified pixels to the given color.
 *
 * @note Ensure the display is initialized before calling this function.
 */
void frame_set_map(GFX_Point point, GFX_Size size, GFX_RGBA_Color color, unsigned char *map[])
{
    if ((point.x < FRAME_WIDTH) && (point.y < FRAME_HEIGHT))
    {
        for (unsigned char y = 0; y < size.height; y++)
        {
            if((point.y + y) >= FRAME_HEIGHT)
            {
                break;
            }

            for (unsigned char x = 0; x < size.width; x++)
            {
                if((point.x + x) >= FRAME_WIDTH)
                {
                    break;
                }

                if (map[x][y])
                {
                    GFX_Point pixel_point = {point.x + x, point.y + y};
                    frame_set_pixel(pixel_point, color);
                }
                else
                {
                    GFX_Point pixel_point = {point.x + x, point.y + y};
                    frame_clear_pixel(pixel_point);
                }
            }
        }
    }
}

/**
 * @brief Sets a specific 2D array in the data cmd_framebuffer.
 *
 * @param point The coordinates of the start pixel to set.
 * @param size The size of the pixel array to set.
 * @param map A 2D array representing which pixels to set with the given color.
 *
 * @details
 * This function sets a specific 2D array in the data cmd_framebuffer, setting the specified pixels to the given color based on the provided color map.
 *
 * @note Ensure the display is initialized before calling this function.
 */
void frame_set_color_map(GFX_Point point, GFX_Size size, GFX_RGBA_Color *map[])
{
    if ((point.x < FRAME_WIDTH) && (point.y < FRAME_HEIGHT))
    {
        for (unsigned char y = 0; y < size.height; y++)
        {
            if((point.y + y) >= FRAME_HEIGHT)
            {
                break;
            }

            for (unsigned char x = 0; x < size.width; x++)
            {
                if((point.x + x) >= FRAME_WIDTH)
                {
                    break;
                }

                GFX_Point pixel_point = {point.x + x, point.y + y};
                frame_set_pixel(pixel_point, map[x][y]);
            }
        }
    }
}

/**
 * @brief Gets the color of a specific pixel in the data cmd_framebuffer.
 *
 * @param point The coordinates of the pixel to get.
 * @param color A pointer to the color structure to store the pixel color.
 *
 * @details
 * This function gets the color of a specific pixel in the data cmd_framebuffer.
 *
 * @note Ensure the display is initialized before calling this function.
 */
void frame_get_pixel(GFX_Point point, GFX_RGBA_Color *color)
{
    if ((point.x < FRAME_WIDTH) && (point.y < FRAME_HEIGHT))
    {
        unsigned char display = ((point.y/COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS) * (FRAME_WIDTH/COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS) + (point.x/COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS));

        unsigned char x = point.x - ((point.x/COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS) * COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS);
        unsigned char y = point.y - ((point.y/COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS) * COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS);

        *color = cmd_framebuffer[display][x][y];
    }
}

/**
 * @brief Gets a specific 2D array in the data cmd_framebuffer.
 *
 * @param point The coordinates of the start pixel to get.
 * @param size The size of the pixel array to get.
 * @param map A 2D array representing which pixels is set (1 for set, 0 for clear).
 *
 * @details
 * This function gets a specific 2D array in the data cmd_framebuffer, retrieving the specified pixels.
 *
 * @note Ensure the display is initialized before calling this function.
 */
void frame_get_map(GFX_Point point, GFX_Size size, unsigned char *map[])
{
    if ((point.x < FRAME_WIDTH) && (point.y < FRAME_HEIGHT))
    {
        for (unsigned char y = 0; y < size.height; y++)
        {
            if((point.y + y) >= FRAME_HEIGHT)
            {
                break;
            }

            for (unsigned char x = 0; x < size.width; x++)
            {
                if((point.x + x) >= FRAME_WIDTH)
                {
                    break;
                }

                GFX_Point pixel_point = {point.x + x, point.y + y};
                GFX_RGBA_Color color = { .red = 0, .green = 0, .blue = 0, .alpha = 0 };

                frame_get_pixel(pixel_point, &color);

                if(color.red != 0 || color.green != 0 || color.blue != 0 || color.alpha != 0)
                {
                    map[x][y] = 1;
                }
                else
                {
                    map[x][y] = 0;
                }
            }
        }
    }
}

/**
 * @brief Gets a specific 2D array in the data cmd_framebuffer.
 *
 * @param point The coordinates of the start pixel to get.
 * @param size The size of the pixel array to get.
 * @param map A 2D array representing which pixel colors are set
 *
 * @details
 * This function gets a specific 2D array in the data cmd_framebuffer, retrieving the specified pixel colors.
 *
 * @note Ensure the display is initialized before calling this function.
 */
void frame_get_color_map(GFX_Point point, GFX_Size size, GFX_RGBA_Color *map[])
{
    if ((point.x < FRAME_WIDTH) && (point.y < FRAME_HEIGHT))
    {
        for (unsigned char y = 0; y < size.height; y++)
        {
            if((point.y + y) >= FRAME_HEIGHT)
            {
                break;
            }

            for (unsigned char x = 0; x < size.width; x++)
            {
                if((point.x + x) >= FRAME_WIDTH)
                {
                    break;
                }

                GFX_Point pixel_point = {point.x + x, point.y + y};
                frame_get_pixel(pixel_point, &map[x][y]);
            }
        }
    }
}

/**
 * @brief Send the cmd_framebuffer to the color matrix display(s).
 *
 * @details
 * This function transfers the contents of the data cmd_framebuffer to the color matrix display(s).
 *
 * @note Ensure the display is initialized before calling this function.
 */
void frame_refresh(void)
{
    color_matrix_display_frame((const GFX_RGBA_Color *)cmd_framebuffer);
}