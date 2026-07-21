# LVGL + ILI9341 Demo (ESP32-S3)

基于 ESP32-S3 的 LVGL 图形库演示项目，使用 SPI 裸驱 ILI9341 显示屏。

## 硬件

| 项目 | 详情 |
|------|------|
| 主控 | ESP32-S3 (N16R8) |
| 屏幕 | ILI9341 240×320 SPI |
| 框架 | ESP-IDF v6.0 |
| GUI | LVGL v9.2 |

### 引脚连接

| ILI9341 | ESP32-S3 |
|---------|----------|
| MOSI    | GPIO 17 |
| CLK     | GPIO 16 |
| CS      | GPIO 15 |
| DC      | GPIO 14 |
| RST     | GPIO 21 |
| BL      | GPIO 47 |

## 快速开始

### 1. 克隆

```bash
git clone <your-repo-url>
cd lvgl_demo
```

### 2. 配置

```bash
idf.py set-target esp32s3
idf.py menuconfig
```

**必须开启：**
- `Component config → ESP PSRAM → Support for external, SPI-connected RAM` → **开启**
- `Component config → ESP PSRAM → SPI RAM config → Mode (QUAD/OCT)` → 选择 **QUAD**

### 3. 编译烧录

```bash
idf.py build flash monitor
```

## 项目结构

```
lvgl_demo/
├── CMakeLists.txt              # 顶层 CMake
├── main/
│   ├── CMakeLists.txt          # 组件注册
│   ├── idf_component.yml       # LVGL 依赖声明
│   ├── main.c                  # 主程序 / LVGL demo
│   ├── ili9341.c / ili9341.h   # ILI9341 SPI 裸驱动
│   ├── lvgl_port.c / lvgl_port.h # LVGL 移植层
│   └── lv_conf.h               # LVGL 配置
└── README.md
```

## 关键实现

### 字节序处理

LVGL 内部使用**小端序**存储颜色（RGB565），而 ILI9341 期望**大端序**。`ili9341_draw_bitmap()` 在发送前自动完成字节交换，无需配置 `LV_COLOR_16_SWAP`。

### SPI 分块传输

ESP32-S3 SPI 硬件单次传输上限约 4092 字节，全屏数据（150KB）自动分块循环发送。

### 内存分配

优先使用 PSRAM，分配失败自动回退到片内 RAM。

## 运行效果

启动后：
1. 全屏红色填充（2 秒）——验证 SPI 驱动正常
2. 进入 LVGL 界面：深蓝色背景 + "Hello, LVGL!" 文字 + 按钮

## 许可证

MIT