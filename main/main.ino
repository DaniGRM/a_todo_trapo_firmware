#include "platform/display/lvgl_port.h"
#include "ui/screens/avatar_screen.h"

AvatarScreen avatar;

void setup() {
    Serial.begin(115200);

    lvgl_port_init();   // display + lvgl
    avatar.create();
}

void loop() {
    lv_timer_handler();
    delay(5);
}
