#ifndef EMM_V5_H
#define EMM_V5_H

#include "main.h"
#include "usart.h"

class Emm_V5 {
public:
    Emm_V5() = delete;

    Emm_V5(uint8_t motor_id, UART_HandleTypeDef *huart)
            : id(motor_id), huart(huart), useUart(true) {};
    Emm_V5(uint8_t motor_id, GPIO_TypeDef *dir_port, uint8_t dir_pin,
            GPIO_TypeDef* step_port, uint8_t step_pin)
             : DIR_GPIO_Port(dir_port), DIR_Pin(dir_pin),
               STEP_GPIO_Port(step_port), STEP_Pin(step_pin),
             id(motor_id), huart(nullptr), useUart(false) {}

    ~Emm_V5() = default;

    /**
     * @brief Set the speed of the motor
     * @param speed The speed of the motor
     * @param acceleration The acceleration of the motor
     * */
    void set_speed(int32_t speed, uint8_t acceleration = 200);

    /**
     * @brief Move the motor a certain number of steps
     * @param steps The number of steps to move the motor
     * @param speed The speed of the motor, 0 is the fastest
     * @param acceleration The acceleration of the motor
     * */
    void steps(int64_t steps, uint16_t speed, uint8_t acceleration = 200);

    /**
     * @brief Check if the motor is OK
     * @warning 功能异常,尚未实现
     * */
    bool is_ok();

    /**
     * @brief Shut down the motor
     * */
    void shut_down();

    /**
     * @brief Get the voltage of the motor
     * @return The voltage of the motor, unit: mV
     * */
    uint16_t get_voltage();

    /**
     * @brief Get the current of the motor
     * @return The current of the motor, unit: mA
     * */
    uint16_t get_current();

    int64_t get_pulses();

    /**
     * @brief 将当前位置角度、位置误差、脉冲数等全部清零。
     * */
    void clear();

    uint8_t id;
private:
    UART_HandleTypeDef *huart;
    GPIO_TypeDef *DIR_GPIO_Port;
    uint16_t DIR_Pin;
    GPIO_TypeDef *STEP_GPIO_Port;
    uint16_t STEP_Pin;

    bool useUart;
};

extern Emm_V5 StepMotor1;
extern Emm_V5 StepMotor2;
extern Emm_V5 StepMotor3;
extern Emm_V5 StepMotor4;

extern Emm_V5 StepMotor5;
extern Emm_V5 StepMotor6;

#endif //EMM_V5_H
