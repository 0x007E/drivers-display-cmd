/**
 * @file frame.h
 * @brief Color Matrix Display frame handling
 *
 * This header file defines the interface to handle multiple displays as a single frame. It provides functions to initialize, clear, set, and get pixel data within all displays, as well as refresh the display with the current frame data. The frame dimensions are defined based on the number of displays and their respective rows and columns.
 *
 * @code
 *                FRAME_WIDTH
 *         |-----------X-----------|
 *         | 0 1 2 3 4 | 5 6 7 8 9 |      
 *    +----+-----------+-----------+
 *    |  0 | 1 1 1 1 1 | 2 2 2 2 2 |
 *    |  1 | 1 1 1 1 1 | 2 2 2 2 2 |
 *  F |  2 | 1 1 1 1 1 | 2 2 2 2 2 |
 *  R |  3 | 1 1 1 1 1 | 2 2 2 2 2 |
 *  A |  4 | 1 1 1 1 1 | 2 2 2 2 2 |
 *  M |  5 | 1 1 1 1 1 | 2 2 2 2 2 |
 *  E |  6 | 1 1 1 1 1 | 2 2 2 2 2 |
 *  | Y----+-----------+-----------+
 *  H |  7 | 3 3 3 3 3 | 4 4 4 4 4 |
 *  E |  8 | 3 3 3 3 3 | 4 4 4 4 4 |
 *  I |  9 | 3 3 3 3 3 | 4 4 4 4 4 |
 *  G | 10 | 3 3 3 3 3 | 4 4 4 4 4 |
 *  H | 11 | 3 3 3 3 3 | 4 4 4 4 4 |
 *  T | 12 | 3 3 3 3 3 | 4 4 4 4 4 |
 *    | 13 | 3 3 3 3 3 | 4 4 4 4 4 |
 *    +--- +-----------+-----------+
 * @endcode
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

#ifndef FRAME_H_
#define FRAME_H_

    #ifndef FRAME_WIDTH
        /**
         * @def COLOR_MATRIX_DISPLAY_NUMBER_OF_DISPLAYS
         * @brief Defines the total number of displays controlled by the driver.
         *
         * @details
         * This macro specifies how many individual displays are connected and managed. The default is 1 displays.
         *
         * @note Override as needed for the actual number of displays in the hardware configuration.
         */
        #define FRAME_WIDTH (2UL * COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS)
    #endif

    #ifndef FRAME_HEIGHT
        /**
         * @def COLOR_MATRIX_DISPLAY_NUMBER_OF_DISPLAYS
         * @brief Defines the total number of displays controlled by the driver.
         *
         * @details
         * This macro specifies how many individual displays are connected and managed. The default is 1 displays.
         *
         * @note Override as needed for the actual number of displays in the hardware configuration.
         */
        #define FRAME_HEIGHT (2UL * COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS)
    #endif

    #include <string.h>

    #include "../../../../core_types/gfx/elements.h"
    #include "../cmd.h"

    void frame_init(void);
    void frame_clear(void);
    void frame_clear_pixel(GFX_Point point);
    void frame_set_pixel(GFX_Point point, GFX_RGBA_Color color);
    void frame_get_pixel(GFX_Point point, GFX_RGBA_Color *color);
    void frame_refresh(void);

#endif /* FRAME_H_ */