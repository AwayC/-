//
// Created by AWAY on 25-10-22.
//

#include "Servo.h"

void Servo::init() {
    set_angle(m_angle);
}

void Servo::set_angle(int degree) {
    if (degree < 0 || degree > SERVO_MAX_ANGLE) {
        return;
    }
    m_angle = degree;
    m_duty = cal_duty();
}

int Servo::cal_duty() {
    int duty = SERVO_MIN_DUTY + (m_angle * (SERVO_MAX_DUTY - SERVO_MIN_DUTY)) / SERVO_MAX_ANGLE;
    return duty;
}


void ServoController::init() {
    for (int i = 0;i < m_servo_num;i ++) {
        Servo* servo = get_servo(i);
        servo->init();
    }

    timer_register_t reg = {
        .htim = &SERVO_TIM_HANDLER,
        .callback = update,
        .data = this,
    };
    int ret = timer_register(reg);

    HAL_TIM_Base_Start_IT(&SERVO_TIM_HANDLER);
}

void ServoController::update(timer_register_t* reg) {
    ServoController* self = static_cast<ServoController*>(reg->data);
    if (self->m_time_count >= SERVO_PWM_PERIOD) {
        self->m_time_count = 0;
    }

    for (int i = 0;i < self->m_servo_num;i ++) {
        Servo* servo = &self->m_servo_vec[i];
        servo->set_gpio(self->m_time_count < servo->get_duty());
    }

    self->m_time_count ++;
}

