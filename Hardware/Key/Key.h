//
// Created by AWAY on 25-10-22.
//

#ifndef KEY_H
#define KEY_H

#include "main.h"

#define KEY_NUM 4

typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
} gpio_t;

static const gpio_t keys[KEY_NUM] = {
    {Key1_GPIO_Port, Key1_Pin},
    {Key2_GPIO_Port, Key2_Pin},
    {Key3_GPIO_Port, Key3_Pin},
    {Key4_GPIO_Port, Key4_Pin},
};

enum KeyState {
    KEY_PRESS = 0,
    KEY_RELEASE = 1,
};

extern volatile KeyState key_states[KEY_NUM];

void Key_init() ;
void Key_update();

#endif //KEY_H
