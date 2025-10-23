//
// Created by AWAY on 25-10-22.
//

#ifndef SERVO_H
#define SERVO_H

#include "timer_register.h"
#include "tim.h"

#define SERVO_TIM_HANDLER htim1

#define SERVO_NUM               4
#define SERVO_PWM_FREQ          100
#define SERVO_MAX_ANGLE         180
#define SERVO_PWM_PERIOD        100
#define SERVO_MIN_DUTY          0
#define SERVO_MAX_DUTY          20

class Servo {
public:
    Servo(int servo_id, GPIO_TypeDef* gpio_port, uint16_t gpio_pin) :
        m_servo_id(servo_id),
        m_gpio_port(gpio_port),
        m_gpio_pin(gpio_pin),
        m_angle(0) { }
    ~Servo() = default;

    void init();
    void set_angle(int degree);
    int get_angle() const {
        return m_angle;
    }
    int get_duty() const {
        return m_duty;
    }
    void set_gpio(bool state) {
        HAL_GPIO_WritePin(m_gpio_port, m_gpio_pin, state ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }

private:

    int cal_duty();
    int m_servo_id;
    int m_angle;
    int m_duty;

    GPIO_TypeDef* m_gpio_port;
    uint16_t m_gpio_pin;
};

class ServoController {
public:
    ServoController(int servo_num, Servo* servo_vec) :
        m_servo_vec(servo_vec),
        m_servo_num(servo_num),
        m_time_count(0) { }
    ~ServoController() = default;

    void init();
    static void update(timer_register_t* reg);

    Servo* get_servo(int id) {
        if (id >= m_servo_num) {
            return nullptr;
        } else {
            return &m_servo_vec[id];
        }
    }

private:
    Servo* m_servo_vec;
    int m_servo_num;

    int m_time_count;
};


#endif //SERVO_H
