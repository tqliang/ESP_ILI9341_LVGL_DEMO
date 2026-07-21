#include <stdlib.h>
#include "esp_timer.h"
#include "esp_heap_caps.h"
#include "lvgl.h"
#include "lvgl_port.h"
#include "ili9341.h"

#define LVGL_BUFFER_LINES  40

static lv_display_t *display = NULL;

static void lvgl_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    ili9341_draw_bitmap(area->x1, area->y1, area->x2 + 1, area->y2 + 1, px_map);
    lv_display_flush_ready(disp);
}

static uint32_t lvgl_tick_cb(void)
{
    return esp_timer_get_time() / 1000;
}

void lvgl_port_init(void)
{
    lv_init();
    lv_tick_set_cb(lvgl_tick_cb);

    display = lv_display_create(LCD_H_RES, LCD_V_RES);
    lv_display_set_flush_cb(display, lvgl_flush_cb);

    size_t buf_size = LCD_H_RES * LCD_V_RES * sizeof(lv_color_t);
    uint8_t *buf1 = heap_caps_malloc(buf_size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!buf1) {
        buf1 = malloc(buf_size);
    }
    assert(buf1);
    lv_display_set_buffers(display, buf1, NULL, buf_size, LV_DISPLAY_RENDER_MODE_FULL);
}