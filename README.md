[![Version: 1.0 Release](https://img.shields.io/badge/Version-1.0%20Release-green.svg)](https://github.com/0x007e/drivers-display-cmd) ![Build](https://github.com/0x007e/drivers-display-cmd/actions/workflows/release.yml/badge.svg) [![License GPLv3](https://img.shields.io/badge/License-GPLv3-lightgrey)](https://www.gnu.org/licenses/gpl-3.0.html)

# `Color Matrix Display Driver`

[![Ask DeepWiki](https://deepwiki.com/badge.svg)](https://deepwiki.com/0x007E/drivers-display-cmd)

This hardware abstracted driver can be used to interact with a single or a set of [Color Matrix Display(s)](https://github.com/0x007e/cmd) over (software-)`TWI`/`I2C`. The library itself is based on the [APA102](https://github.com/0x007e/drivers-led-apa102) driver and fully abstracted. In the `APA102` driver the `TWI`/`I2C` library can be exchanged with any other platform. It only has to impelement the [twi.h](https://0x007e.github.io/drivers-display-cmd/twi_8c.html)- or the [twi_soft.h](https://0x007e.github.io/drivers-display-cmd/twi__soft_8c.html)-header.

## File Structure

![File Structure](https://0x007e.github.io/drivers-display-cmd/cmd_8c__incl.png)

```
drivers/
├── led/
|   └── apa102/
|       ├── apa102.c
|       └── apa102.h
└── display/
    ├── font/
    |   ├── font.h
    |   ├── font.c
    |   └── fonts/
    |       └── font_5x7_ascii.c
    └── cmd/
        ├── cmd.c
        ├── cmd.h
        ├── frame/
        |   ├── frame.c
        |   └── frame.h
        └── text/
            ├── text.c
            └── text.h

hal/
├── common/
|   └── enums/
|       └── SPI_enums.h
└── avr(0)/
    └── spi/
        ├── spi.c
        └── spi.h

core_types/
└── gfx/
    ├── color.c
    └── elements.h

utils/
└── macros/
    └── stringify.h
```

> The plattform `avr`/`avr0` can completely be exchanged with any other hardware abstraction library. Note that all unused plattfomrs in `./hal` folder should be deleted to prevent compliling issues!

## Downloads

The library can be downloaded (`zip` or `tar`), cloned or used as submodule in a project.

| Type      | File               | Description              |
|:---------:|:------------------:|:-------------------------|
| Library   | [zip](https://github.com/0x007E/drivers-display-cmd/releases/latest/download/library.zip) / [tar](https://github.com/0x007E/drivers-display-cmd/releases/latest/download/library.tar.gz) | SSD130X display library including all required libraries (including `hal-avr(0)-twi` and `hal-avr(0)-twi_soft`). |

### Using with `git clone`

```sh
mkdir -p ./drivers/led
git clone https://github.com/0x007E/drivers-led-apa102.git    ./drivers/led
mv ./drivers/led/drivers-led-apa102                           ./drivers/led/apa102   

mkdir -p ./drivers/display
git clone https://github.com/0x007E/drivers-display-font.git  ./drivers/display
mv ./drivers/display/drivers-display-font                     ./drivers/display/font

mkdir -p ./drivers/display/
git clone https://github.com/0x007E/drivers-display-cmd.git   ./drivers/display
mv ./drivers/display/drivers-display-cmd                      ./drivers/display/cmd

mkdir -p ./core_types/
git clone https://github.com/0x007E/core_types-gfx.git          ./core_types
mv ./core_types/core_types-gfx                                  ./core_types/gfx

mkdir -p ./hal/
git clone https://github.com/0x007E/hal-common.git            ./hal
mv ./hal/hal-common                                           ./hal/common

# !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
# Hardware abstraction layer of TWI (Must fit the used plattform)
mkdir -p ./hal/avr0/
git clone https://github.com/0x007E/hal-avr0-spi.git          ./hal/avr0
mv ./hal/avr0/hal-avr0-spi                                    ./hal/avr0/spi
# !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

mkdir -p ./utils/
git clone https://github.com/0x007E/utils-macros.git          ./utils
mv ./utils/utils-macros                                       ./utils/macros
```

### Using as `git submodule`

```sh
git submodule add https://github.com/0x007E/drivers-led-apa102.git    ./drivers/led/apa102
git submodule add https://github.com/0x007E/drivers-display-font.git  ./drivers/display/font
git submodule add https://github.com/0x007E/drivers-display-cmd.git   ./drivers/display/cmd

git submodule add https://github.com/0x007E/core_types-gfx.git          ./core_types/gfx

git submodule add https://github.com/0x007E/hal-common.git            ./hal/common
# !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
# Hardware abstraction layer of TWI (Must fit the used plattform)
git submodule add https://github.com/0x007E/hal-avr0-spi.git          ./hal/avr0/spi
# !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

git submodule add https://github.com/0x007E/utils-macros.git          ./utils/macros
```

## Programming

```c
#include "../lib/drivers/display/cmd/cmd.h"

// FRAME-Mode
#include "../lib/drivers/display/cmd/frame/frame.h"

// Text-Mode (FRAME required)
#include "../lib/drivers/display/cmd/text/text.h"
```

It is possible to work with the basic color matrix display (low-level-driver) functions (for details see cmd.h). The `frame` therfore has the size of all displays orderd in a row:

```c
static unsigned char frame[PIXEL_WIDTH];
```

```
B +-----------+-----------+-----------+
I | Display 1 | Display 2 | Display n |
T +-----------+-----------+-----------+
0 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
1 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
2 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
3 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
4 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
5 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
6 | 1 1 1 1 1 | 2 2 2 2 2 | n n n n n |
  +-----------+-----------+-----------+
  | 0 1 2 3 4 | 5 6 7 8 9 | 10  -  14 |
  +-----------+---FRAME---+-----------+
```

```c
int main(void)
{
    spi_init(SPI_MSB, SPI_Rising, SPI_Rising);

    // It is possible to work with the basic cmd (low-level-driver) functions (for details see cmd.h)
    cmd_init();
	color_matrix_display_clear_all();
    color_matrix_display_frame(frame);
}
```

To handle the display as a grpahic frame a better approach would be tu use the implemented `frame` (frontend) functions.

### Frame - Drawing Mode

If the frame library is used the pixel is addressed within its `x` and `y`-coordinates and the color matrix display itself can be arranged horizontally and vertically:

```
              FRAME_WIDTH
       |-----------X-----------|
       | 0 1 2 3 4 | 5 6 7 8 9 |      
  +----+-----------+-----------+
  |  0 | 1 1 1 1 1 | 2 2 2 2 2 |
  |  1 | 1 1 1 1 1 | 2 2 2 2 2 |
F |  2 | 1 1 1 1 1 | 2 2 2 2 2 |
R |  3 | 1 1 1 1 1 | 2 2 2 2 2 |
A |  4 | 1 1 1 1 1 | 2 2 2 2 2 |
M |  5 | 1 1 1 1 1 | 2 2 2 2 2 |
E |  6 | 1 1 1 1 1 | 2 2 2 2 2 |
| Y----+-----------+-----------+
H |  7 | 3 3 3 3 3 | 4 4 4 4 4 |
E |  8 | 3 3 3 3 3 | 4 4 4 4 4 |
I |  9 | 3 3 3 3 3 | 4 4 4 4 4 |
G | 10 | 3 3 3 3 3 | 4 4 4 4 4 |
H | 11 | 3 3 3 3 3 | 4 4 4 4 4 |
T | 12 | 3 3 3 3 3 | 4 4 4 4 4 |
  | 13 | 3 3 3 3 3 | 4 4 4 4 4 |
  +--- +-----------+-----------+
```

So the specific pixel can be addressed as `GFX_Point` with `x` and `y` coordinates:

```c
    // FRAME-Mode
    frame_init();
    frame_clear();

    GFX_RGBA_Color color = {.red = 0xF0, .green = 0x0F, .blue = 0xFF, .alpha = 0x0F};
    GFX_Point point = { .x = 0, .y = 0};

    while (1)
    {
        frame_set_pixel(point, color);
        frame_refresh();
        _delay_ms(1000);

        frame_clear_pixel(point);
        frame_refresh();
        _delay_ms(1000);
    }
```

> Details on how-to-use/setup the `frame`-mode can be found [here](https://github.com/0x007e/cmd/blob/main/demo/frame/main.c).

### TEXT - String/Text Mode

If the textmodule is used the frame itself can be mapped with text. The point itself only support positive numbers, so the text library sets a virtual zero at `x=FONT_WIDTH` and `y=FONT_HEIGHT`. The size of the frame is therfore extendet to `WIDTH=(2 * FONT_WIDTH + FRAME_WIDTH)` and `HEIGHT=(2 * FONT_HEIGHT + FRAME_HEIGHT)`. To get the visible zero of the frame a special function (`text_zero_origin`) is offerd.

> Note that `(0|0)` is outside the frame! To get the virtual zero call `text_zero_origin`!

An example howto create a horizontal scrolling text can be found below:

```c
    // Display Structure:
    //
    // +---+---+
    // | 1 | 2 |
    // +---+---+
    // | 3 | 4 |
    // +---+---+

    GFX_RGBA_Color color = {.red = 0xF0, .green = 0x0F, .blue = 0xFF, .alpha = 0x0F};
    GFX_Point point = text_zero_origin();

    char text[] = "  Hello World!  ";
    const char *visible_text = text;

    while(1)
    {
        frame_clear();
        frame_refresh();

        point.x--;

        map_text_to_frame(point, visible_text, color);

        frame_refresh();
        _delay_ms(500);

        if(point.x == 0)
        {
            point = text_zero_origin();
            visible_text++;

            if(*visible_text == '\0')
            {
                visible_text = text;
            }
        }

    }
```

> Details on how-to-use/setup the `frame`-mode can be found [here](https://github.com/0x007e/cmd/blob/main/demo/text/main.c).

# Additional Information

| Type     | Link                                  | Description                  |
|:--------:|:-------------------------------------:|:-----------------------------|
| CMD      | [site](https://github.com/0x007e/cmd) | Color Matrix Display Project |

---

R. GAECHTER