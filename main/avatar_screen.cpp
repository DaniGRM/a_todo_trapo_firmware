#include "ui/screens/avatar_screen.h"
#include "ui/theme/colors.h"
#include <Arduino.h>

void AvatarScreen::create()
{
    screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, COLOR_BG, 0);
    lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

    lv_scr_load(screen);

    // --- Avatar 1 ---
    avatar1 = lv_btn_create(screen);
    lv_obj_set_size(avatar1, 180, 180);
    lv_obj_set_style_radius(avatar1, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(avatar1, COLOR_SOFT_YELLOW, 0);
    lv_obj_align(avatar1, LV_ALIGN_LEFT_MID, 40, 0);
    lv_obj_add_event_cb(avatar1, on_avatar_clicked, LV_EVENT_CLICKED, (void*)1);

    lv_obj_t* label1 = lv_label_create(avatar1);
    lv_obj_set_style_text_color(avatar1, COLOR_DARK_PURPLE, LV_PART_MAIN);
    lv_obj_set_style_text_font(label1, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_label_set_text(label1, "Danie");
    lv_obj_center(label1);

    // --- Avatar 2 ---
    avatar2 = lv_btn_create(screen);
    lv_obj_set_size(avatar2, 180, 180);
    lv_obj_set_style_radius(avatar2, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(avatar2, COLOR_SOFT_YELLOW, 0);
    lv_obj_align(avatar2, LV_ALIGN_RIGHT_MID, -40, 0);
    lv_obj_add_event_cb(avatar2, on_avatar_clicked, LV_EVENT_CLICKED, (void*)2);

    lv_obj_t* label2 = lv_label_create(avatar2);
    lv_obj_set_style_text_color(avatar2, COLOR_DARK_PURPLE, LV_PART_MAIN);
    lv_obj_set_style_text_font(label2, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_label_set_text(label2, "La carmen");
    lv_obj_center(label2);
}

void AvatarScreen::destroy()
{
    if (screen) {
        lv_obj_del(screen);
        screen = nullptr;
    }
}

void AvatarScreen::on_avatar_clicked(lv_event_t* e)
{
    uint32_t id = (uint32_t)lv_event_get_user_data(e);
    Serial.printf("Avatar %lu seleccionado\n", id);
}
