//
// Created by AWAY on 25-10-12.
//

#ifndef TIMER_REGISTER_H
#define TIMER_REGISTER_H

#include "tim.h"
#include "main.h"

typedef struct timer_register_t timer_register_t;

#define TIM_CALLBACK(func)  void (*func)(timer_register_t*)
#define TIM_MAX_REGISTER_NUM 4

struct timer_register_t {
    TIM_HandleTypeDef *htim;
    TIM_CALLBACK(callback);
    void* data;
};

int timer_register(timer_register_t);


#endif //TIMER_REGISTER_H
