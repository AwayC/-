//
// Created by AWAY on 25-10-12.
//

#include "timer_register.h"

timer_register_t timer_register_arr[TIM_MAX_REGISTER_NUM];
uint8_t timer_registered_map[TIM_MAX_REGISTER_NUM] = {0};

int timer_register(timer_register_t timer_register) {
    for (int i = 0;i < TIM_MAX_REGISTER_NUM; i++) {
        if (timer_registered_map[i] == 0) {
            timer_register_arr[i] = timer_register;
            timer_registered_map[i] = 1;
            return 0;
        }
    }

    return -1;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    for (int i = 0;i < TIM_MAX_REGISTER_NUM; i++) {
        if (timer_registered_map[i] == 1 &&
            timer_register_arr[i].htim == htim &&
            timer_register_arr[i].callback != NULL) {
            timer_register_arr[i].callback(&timer_register_arr[i]);
        }
    }
}