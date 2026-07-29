/**
 * @file cmd.c
 * @brief Implementation of color matrix display functions using drivers-led-apa102 interface.
 *
 * This source file provides functions to initialize and control color matrix display(s) with addressable APA102 LEDs, including character transmission, data per display and frame transmission. It utilizes the APA102 LED driver interface for SPI communication and color control.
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

#include "cmd.h"

/**
 * @brief Initialize the color matrix display interface and hardware.
 *
 * @details
 * This function initializes the APA102 leds on the color matrix display. After external SPI initialization, it starts with the init routine of the APA102 LED driver, followed by clearing all LEDs on the display to ensure a known state. It prepares the display for subsequent frame transmissions.
 *
 * @note This function must be called before any other display operations. It assumes the APA102 LED preprocessor definitions and color matrix display definitions are correctly defined.
 */
void color_matrix_display_init(void)
{
    apa102_init();
    color_matrix_display_clear_all();
}

/**
 * @brief Clear all LEDs on the color matrix display.
 *
 * @details
 * This function clears all LEDs on the color matrix display by disabling all leds on the display. It is important that the `APA102_NUMBER_OF_LEDS` definition is correctly set. The function then constructs and transmits a full APA102 data frame with all LEDs turned off. It sends the start-of-frame (SOF) sequence, followed by the LED off command for each LED in the display, and concludes with the end-of-frame (EOF) sequence.
 *
 * @note Ensure the display and `spi` is initialized before calling this function.
 */
void color_matrix_display_clear_all(void)
{
    apa102_leds_off();
}

/**
 * @brief Send a full data frame with specified color and intensity to the APA102 leds of the color matrix display(s).
 *
 * @param *frame Pointer to an array of GFX_RGBA_Color structures containing intensity and RGB color values for each LED on the display.
 *
 * @details
 * This function sends a complete data frame to the color matrix display(s) using the APA102 LED driver interface. It constructs the frame by iterating through the provided array of GFX_RGBA_Color structures, extracting the intensity and RGB values for each LED, and transmitting them in the required APA102 format. The function handles multiple displays and ensures that all LEDs are updated according to the provided frame data.
 *
 * @note Ensure the display is initialized before calling this function.
 * 
 * Data order:
 * 
 * @code
 * B +-----------+-----------+-----------+
 * I | Display 1 | Display 2 | Display n |
 * T +-----------+-----------+-----------+
 * 0 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
 * 1 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
 * 2 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
 * 3 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
 * 4 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
 * 5 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
 * 6 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
 *   +-----------+-----------+-----------+
 *   | 0 1 2 3 4 | 5 6 7 8 9 | 10  -  14 |
 *   +-----------+---FRAME---+-----------+
 * @endcode
 */
void color_matrix_display_frame(const GFX_RGBA_Color *frame)
{
    APA102_SOF();

    for(unsigned int i = 0; i < COLOR_MATRIX_DISPLAY_NUMBER_OF_DISPLAYS * COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS * COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS; i++)
    {
        GFX_RGBA_Color color = frame[i];
        color.alpha = (((color.alpha)>>3) & APA102_MAX_INTENSITY);
        apa102_led(&color);
    }

    APA102_EOF();
}
