#include "platform/display/lvgl_port.h"

#include <TFT_eSPI.h>
#include <lvgl.h>

// --- Display ---
static TFT_eSPI tft = TFT_eSPI();

// --- LVGL buffer ---
// Buffer parcial: ancho completo x 20 líneas
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf1[320 * 20];

// --- Flush callback ---
static void tft_flush_cb(lv_disp_drv_t* disp,
                         const lv_area_t* area,
                         lv_color_t* color_p)
{
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t*)color_p, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

void lvgl_port_init()
{
    // --- TFT ---
    tft.init();
    tft.setRotation(1);   // Ajusta si lo necesitas
    tft.invertDisplay(1);
    tft.fillScreen(TFT_BLACK);

    // --- LVGL ---
    lv_init();

    lv_disp_draw_buf_init(&draw_buf, buf1, NULL, 320 * 20);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);

    disp_drv.hor_res = 480;
    disp_drv.ver_res = 320;
    disp_drv.flush_cb = tft_flush_cb;
    disp_drv.draw_buf = &draw_buf;

    lv_disp_drv_register(&disp_drv);
}
