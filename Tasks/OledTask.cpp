//
// Created by AWAY on 25-10-22.
//

#include "Public.h"

#include "OLED/oled.h"

extern volatile int SR04_dis;


void StartOledTask(void *pvParameters) {
    static char buf[50];
    OLED_Init();

    while (1) {
        OLED_NewFrame();
        OLED_PRINT(buf, 0, 0, "started");
        OLED_PRINT(buf, 0, 10, "dis:%d", SR04_dis);
        OLED_ShowFrame();
        delay(30);
    }
}