//
// Created by AWAY on 25-10-23.
//

#ifndef SR04_H
#define SR04_H

#include "main.h"
#include "tim.h"
#include "timer_register.h"
#include "FreeRTOS.h"
#include "semphr.h"

#define SR04_COUNT_TIMER htim1
#define SR04_EXIT_PIN Red_IN_Pin
#define SR04_TRIG_PIN Red_OUT_Pin
#define SR04_TRIG_PORT Red_OUT_GPIO_Port



class SR04 {
public:
    SR04(TIM_HandleTypeDef *htim) : m_htim(htim) {};
    ~SR04() = default;
    uint32_t getDistance();
    void init();
    void EXTI_Cb();



private:
    static void countCb(timer_register_t* reg);


    TIM_HandleTypeDef *m_htim;
    int m_cnt = 0;
    volatile enum {
        S_DOWN,
        S_UP,
        S_FINISH
    } m_stat;

    SemaphoreHandle_t m_finish_sem;
};

extern SR04 sr04;


#endif //SR04_H
