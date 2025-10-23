//
// Created by AWAY on 25-10-22.
//
#include "Key.h"

void Key_Init(void) {

}

void Key_Update(void) {
    for (int i = 0;i < KEY_NUM;i ++) {
        key_states[i] = static_cast<KeyState>(HAL_GPIO_ReadPin(keys[i].port, keys[i].pin));
    }
}