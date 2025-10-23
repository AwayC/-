//
// Created by AWAY on 25-10-23.
//

#include "SR04.h"
#include "FreeRTOS.h"

#define delayus(x) do { \
        __HAL_TIM_SET_COUNTER(&SR04_COUNT_TIMER, 0); \
        while(__HAL_TIM_GET_COUNTER(&SR04_COUNT_TIMER) < (x)); \
    } while(0)


SR04 sr04 = SR04(&SR04_COUNT_TIMER);

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_9)
    {
        sr04.EXTI_Cb();
    }
}

void SR04::EXTI_Cb() {
    switch (m_stat) {
        case S_UP: {
            HAL_TIM_Base_Stop_IT(&SR04_COUNT_TIMER);
            m_stat = S_FINISH;

            BaseType_t xHigherPriorityTaskWoken = pdFALSE;
            xSemaphoreGiveFromISR(m_finish_sem, &xHigherPriorityTaskWoken);
            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
            break;
        }
        case S_DOWN: {
            m_cnt = 0;
            __HAL_TIM_SET_COUNTER(&SR04_COUNT_TIMER, 0);
            m_stat = S_UP;
            break;
        }
        case S_FINISH: {
            break;
        }
    }


}


void SR04::init() {
    timer_register_t reg = {
        .htim = &SR04_COUNT_TIMER,
        .callback = countCb,
        .data = this
    };

    m_finish_sem = xSemaphoreCreateBinary();
}

uint32_t SR04::getDistance() {
    xSemaphoreTake(m_finish_sem, (TickType_t)0);


    m_stat = S_DOWN;
    HAL_TIM_Base_Start_IT(&SR04_COUNT_TIMER);

    HAL_GPIO_WritePin(SR04_TRIG_PORT, SR04_TRIG_PIN, GPIO_PIN_RESET);
    delayus(15);
    HAL_GPIO_WritePin(SR04_TRIG_PORT, SR04_TRIG_PIN, GPIO_PIN_SET);


    if (xSemaphoreTake(m_finish_sem, pdMS_TO_TICKS(100)) == pdTRUE)
    {
        int us = __HAL_TIM_GET_COUNTER(&SR04_COUNT_TIMER) + m_cnt * 1000;
        int dis = us * 360 / 20000; // cm
        return dis;
    }
    else
    {
        HAL_TIM_Base_Stop_IT(&SR04_COUNT_TIMER);
        m_stat = S_FINISH;
        return 0;
    }
}

void SR04::countCb(timer_register_t *reg) {
    SR04* self = static_cast<SR04*>(reg->data);
    if (self->m_stat == S_UP) {
        self->m_cnt++;
    }
}
