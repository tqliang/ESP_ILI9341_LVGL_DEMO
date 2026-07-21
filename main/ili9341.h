#ifndef ILI9341_H
#define ILI9341_H

#include <stdint.h>

#define PIN_LCD_MOSI    17
#define PIN_LCD_CLK     16
#define PIN_LCD_CS      15
#define PIN_LCD_DC      14
#define PIN_LCD_RST     21
#define PIN_LCD_BL      47

#define LCD_H_RES        240
#define LCD_V_RES        320

void ili9341_init(void);
void ili9341_draw_bitmap(int x1, int y1, int x2, int y2, const void *color_data);

#endif