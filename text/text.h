/**
 * @file text.h
 * @brief Color Matrix Display text rendering
 *
 * This header file defines the interface for rendering text on the color matrix display. It provides functions to map individual characters and strings to the display frame and returns a virtual zero point.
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

#ifndef TEXT_H_
#define TEXT_H_

    #include "../frame/frame.h"
    #include "../../font/font.h"

    GFX_Point text_zero_origin(void);
    void map_character_to_frame(GFX_Point point, const char character, GFX_RGBA_Color color);
    void map_text_to_frame(GFX_Point point, const char *text, GFX_RGBA_Color color);

#endif /* TEXT_H_ */