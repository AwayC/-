//
// Created by AWAY on 25-10-22.
//

#include "Public.h"

#include "tim.h"
#include "Emm_V5/CoreXY.h"
#include "Key/Key.h"
#include "Emm_V5/Machine.h"
#include "SR04/SR04.h"

volatile int SR04_dis;

CoreXY CoreXY1(&StepMotor1, &StepMotor2);

Machine machine(CoreXY1, &StepMotor3, &StepMotor4);

void Catch(int32_t X1, int32_t Y1, int32_t X2, int32_t Y2);

void StartKeyTask(void* argment) {
    const auto key_move_speed = 150;

    Key_init();

    while (1) {
        Key_update();

        if (!machine.corexy.is_busy()) {
            machine.corexy.speed(
                    key_states[0] == KEY_PRESS ? -key_move_speed : key_states[1] == KEY_PRESS ? key_move_speed : 0,
                    key_states[2] == KEY_PRESS ? -key_move_speed : key_states[3] == KEY_PRESS ? key_move_speed : 0,
                    230);
        }
        delay(10);
    }


}

void StartCtrlTask(void *argument) {
    sr04.init();
    SR04_dis = 0;
    while (1) {
        int SR04_dis = sr04.getDistance();
        if (SR04_dis > 0 && SR04_dis < 50) {
            //todo open door
        }
        delay(200);
    }
}

