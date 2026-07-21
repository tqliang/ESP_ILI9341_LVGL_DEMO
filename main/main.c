#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "lvgl.h"
#include "ili9341.h"
#include "lvgl_port.h"

static void lvgl_demo(void)
{
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x003366), 0);

    lv_obj_t *label = lv_label_create(scr);
    lv_label_set_text(label, "Hello, LVGL!\nESP32-S3 + ILI9341");
    lv_obj_set_style_text_color(label, lv_color_white(), 0);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_14, 0);
    lv_obj_center(label);

    lv_obj_t *btn = lv_button_create(scr);
    lv_obj_set_size(btn, 120, 50);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -40);

    lv_obj_t *btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Click Me");
    lv_obj_center(btn_label);
}

void app_main(void)
{
    ili9341_init();

    uint8_t *test_buf = malloc(240 * 320 * 2);
    assert(test_buf);
    for (int i = 0; i < 240 * 320; i++) {
        test_buf[i * 2]     = 0x00;
        test_buf[i * 2 + 1] = 0xF8;
    }
    ili9341_draw_bitmap(0, 0, 240, 320, test_buf);
    free(test_buf);
    vTaskDelay(pdMS_TO_TICKS(2000));

    lvgl_port_init();
    lvgl_demo();

    while (1) {
        uint32_t delay = lv_timer_handler();
        vTaskDelay(pdMS_TO_TICKS(delay > 5 ? delay : 5));
    }
}