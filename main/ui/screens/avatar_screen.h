#pragma once
#include <lvgl.h>

class AvatarScreen {
public:
    void create();
    void destroy();

private:
    lv_obj_t* screen = nullptr;
    lv_obj_t* avatar1 = nullptr;
    lv_obj_t* avatar2 = nullptr;

    static void on_avatar_clicked(lv_event_t* e);
};
