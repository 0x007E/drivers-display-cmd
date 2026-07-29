/**
 * @file cmd.h
 * @brief Color Matrix Display control interface
 *
 * This header file defines the interface for controlling color matrix display(s) [0x007e/cmd](https://github.com/0x007e/cmd), including configuration macros for the color matrix display(s). Functions are provided to initialize/clear display hardware and send data frames via the APA102 LED driver interface to control any LED colors and intensity. The driver supports multiple displays.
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

#ifndef COLOR_MATRIX_DISPLAY_H_
#define COLOR_MATRIX_DISPLAY_H_

    #ifndef COLOR_MATRIX_DISPLAY_NUMBER_OF_DISPLAYS
        /**
         * @def COLOR_MATRIX_DISPLAY_NUMBER_OF_DISPLAYS
         * @brief Defines the total number of displays controlled by the driver.
         *
         * @details
         * This macro specifies how many individual displays are connected and managed. The default is 1 displays.
         *
         * @note Override as needed for the actual number of displays in the hardware configuration.
         */
        #define COLOR_MATRIX_DISPLAY_NUMBER_OF_DISPLAYS 1UL
    #endif

    #ifndef COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS
        /**
         * @def COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS
         * @brief Defines the number of columns on each display.
         *
         * @details
         * This macro indicates how many columns on the display are available for LED control. The default is 5 columns.
         *
         * @note Modify this value if the display columns are different from the default.
         */
        #define COLOR_MATRIX_DISPLAY_NUMBER_OF_COLUMNS 5UL
    #endif

    #ifndef COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS
        /**
         * @def COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS
         * @brief Defines the number of rows on each display.
         *
         * @details
         * This macro indicates how many rows on the display are available for LED control. The default is 7 rows.
         *
         * @note Modify this value if the display rows are different from the default.
         */
        #define COLOR_MATRIX_DISPLAY_NUMBER_OF_ROWS 7UL
    #endif

    #include "../../led/apa102/apa102.h"

    void color_matrix_display_init(void);
    void color_matrix_display_clear_all(void);
    void color_matrix_display_frame(const GFX_RGBA_Color *frame);

#endif /* COLOR_MATRIX_DISPLAY_H_ */