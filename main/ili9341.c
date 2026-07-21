#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "ili9341.h"

static const char *TAG = "ILI9341";

static spi_device_handle_t spi_dev = NULL;

static void ili9341_write_cmd(uint8_t cmd)
{
    gpio_set_level(PIN_LCD_DC, 0);
    spi_transaction_t t = {
        .length = 8,
        .tx_data = {cmd},
        .flags = SPI_TRANS_USE_TXDATA,
    };
    spi_device_polling_transmit(spi_dev, &t);
}

static void ili9341_write_data(uint8_t data)
{
    gpio_set_level(PIN_LCD_DC, 1);
    spi_transaction_t t = {
        .length = 8,
        .tx_data = {data},
        .flags = SPI_TRANS_USE_TXDATA,
    };
    spi_device_polling_transmit(spi_dev, &t);
}

static void ili9341_write_data16(uint16_t data)
{
    gpio_set_level(PIN_LCD_DC, 1);
    spi_transaction_t t = {
        .length = 16,
        .tx_data = {(data >> 8) & 0xFF, data & 0xFF},
        .flags = SPI_TRANS_USE_TXDATA,
    };
    spi_device_polling_transmit(spi_dev, &t);
}

static void ili9341_set_window(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    ili9341_write_cmd(0x2A);
    ili9341_write_data16(x1);
    ili9341_write_data16(x2);

    ili9341_write_cmd(0x2B);
    ili9341_write_data16(y1);
    ili9341_write_data16(y2);

    ili9341_write_cmd(0x2C);
}

void ili9341_init(void)
{
    gpio_config_t io_cfg = {
        .pin_bit_mask = (1ULL << PIN_LCD_DC) | (1ULL << PIN_LCD_RST) | (1ULL << PIN_LCD_BL),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_cfg);

    gpio_set_level(PIN_LCD_BL, 1);

    gpio_set_level(PIN_LCD_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(PIN_LCD_RST, 0);
    vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(PIN_LCD_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(120));

    spi_bus_config_t bus_cfg = {
        .mosi_io_num = PIN_LCD_MOSI,
        .miso_io_num = -1,
        .sclk_io_num = PIN_LCD_CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4092,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &bus_cfg, SPI_DMA_CH_AUTO));

    spi_device_interface_config_t dev_cfg = {
        .mode = 3,
        .clock_speed_hz = 10 * 1000 * 1000,
        .spics_io_num = PIN_LCD_CS,
        .queue_size = 7,
    };
    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &dev_cfg, &spi_dev));

    ili9341_write_cmd(0x01);
    vTaskDelay(pdMS_TO_TICKS(120));

    ili9341_write_cmd(0xCB);
    ili9341_write_data(0x39); ili9341_write_data(0x2C);
    ili9341_write_data(0x00); ili9341_write_data(0x34);
    ili9341_write_data(0x02);

    ili9341_write_cmd(0xCF);
    ili9341_write_data(0x00); ili9341_write_data(0xC1);
    ili9341_write_data(0x30);

    ili9341_write_cmd(0xE8);
    ili9341_write_data(0x85); ili9341_write_data(0x00);
    ili9341_write_data(0x78);

    ili9341_write_cmd(0xEA);
    ili9341_write_data(0x00); ili9341_write_data(0x00);

    ili9341_write_cmd(0xED);
    ili9341_write_data(0x64); ili9341_write_data(0x03);
    ili9341_write_data(0x12); ili9341_write_data(0x81);

    ili9341_write_cmd(0xF7);
    ili9341_write_data(0x20);

    ili9341_write_cmd(0xC0);
    ili9341_write_data(0x23);

    ili9341_write_cmd(0xC1);
    ili9341_write_data(0x10);

    ili9341_write_cmd(0xC5);
    ili9341_write_data(0x3E); ili9341_write_data(0x28);

    ili9341_write_cmd(0xC7);
    ili9341_write_data(0x86);

    ili9341_write_cmd(0x36);
    ili9341_write_data(0x48);

    ili9341_write_cmd(0x3A);
    ili9341_write_data(0x55);

    ili9341_write_cmd(0xB1);
    ili9341_write_data(0x00); ili9341_write_data(0x18);

    ili9341_write_cmd(0xB6);
    ili9341_write_data(0x08); ili9341_write_data(0x82);
    ili9341_write_data(0x27);

    ili9341_write_cmd(0xF2);
    ili9341_write_data(0x00);

    ili9341_write_cmd(0x26);
    ili9341_write_data(0x01);

    ili9341_write_cmd(0xE0);
    ili9341_write_data(0x0F); ili9341_write_data(0x31);
    ili9341_write_data(0x2B); ili9341_write_data(0x0C);
    ili9341_write_data(0x0E); ili9341_write_data(0x08);
    ili9341_write_data(0x4E); ili9341_write_data(0xF1);
    ili9341_write_data(0x37); ili9341_write_data(0x07);
    ili9341_write_data(0x10); ili9341_write_data(0x03);
    ili9341_write_data(0x0E); ili9341_write_data(0x09);
    ili9341_write_data(0x00);

    ili9341_write_cmd(0xE1);
    ili9341_write_data(0x00); ili9341_write_data(0x0E);
    ili9341_write_data(0x14); ili9341_write_data(0x03);
    ili9341_write_data(0x11); ili9341_write_data(0x07);
    ili9341_write_data(0x31); ili9341_write_data(0xC1);
    ili9341_write_data(0x48); ili9341_write_data(0x08);
    ili9341_write_data(0x0F); ili9341_write_data(0x0C);
    ili9341_write_data(0x31); ili9341_write_data(0x36);
    ili9341_write_data(0x0F);

    ili9341_write_cmd(0x11);
    vTaskDelay(pdMS_TO_TICKS(120));

    ili9341_write_cmd(0x29);
    vTaskDelay(pdMS_TO_TICKS(20));

    ESP_LOGI(TAG, "ILI9341 initialized");
}

void ili9341_draw_bitmap(int x1, int y1, int x2, int y2, const void *color_data)
{
    ili9341_set_window(x1, y1, x2 - 1, y2 - 1);

    int pixels = (x2 - x1) * (y2 - y1);
    int bytes = pixels * 2;
    const uint8_t *src = (const uint8_t *)color_data;

    gpio_set_level(PIN_LCD_DC, 1);

    static uint8_t swap_buf[4092];
    int chunk = 4092;
    while (bytes > 0) 
    {
        int n = (bytes > chunk) ? chunk : bytes;
        for (int i = 0; i < n; i += 2) 
        {
            swap_buf[i]     = src[i + 1];
            swap_buf[i + 1] = src[i];
        }
        spi_transaction_t t = 
        {
            .length = n * 8,
            .tx_buffer = swap_buf,
        };
        spi_device_polling_transmit(spi_dev, &t);
        src += n;
        bytes -= n;
    }
}