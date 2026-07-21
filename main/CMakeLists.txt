idf_component_register(SRCS "ili9341.c" "lvgl_port.c" "main.c"
                    INCLUDE_DIRS "."
                    REQUIRES lvgl esp_driver_spi esp_driver_gpio)