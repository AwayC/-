#include "Emm_V5.h"
#include <iostream>

Emm_V5 StepMotor5(1,
            Motor5_DIR_GPIO_Port, Motor5_DIR_Pin,
            Motor5_STEP_GPIO_Port, Motor5_STEP_Pin);
Emm_V5 StepMotor6(1,
            Motor6_DIR_GPIO_Port, Motor6_DIR_Pin,
            Motor6_STEP_GPIO_Port, Motor6_STEP_Pin);

Emm_V5 StepMotor4(1, &huart3);

Emm_V5 StepMotor3(1, &huart4);

Emm_V5 StepMotor2(1, &huart5);

Emm_V5 StepMotor1(1, &huart6);

void Emm_V5::set_speed(int32_t speed, uint8_t acceleration) {
    static uint8_t TxBuffer[8]{0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6B};
    uint8_t RxBuffer[4]{0x00, 0x00, 0x00, 0x00};
    TxBuffer[0] = id;
    TxBuffer[2] = speed > 0 ? 1 : 0;
    speed = std::abs(speed);
    TxBuffer[3] = speed >> 8;
    TxBuffer[4] = speed;
    TxBuffer[5] = acceleration;
    HAL_UART_Transmit(huart, TxBuffer, std::size(TxBuffer), 500);
    HAL_UART_Receive(huart, RxBuffer, std::size(RxBuffer), 500);
}

void Emm_V5::steps(int64_t steps, uint16_t speed, uint8_t acceleration) {
    static uint8_t TxBuffer[13]{0x00, 0xFD, 0x00, 0x00, 0x00, 0x00, 0x00,
                                0x00, 0x00, 0x00, 0x00, 0x00, 0x6B};
    uint8_t RxBuffer[4]{0x00, 0x00, 0x00, 0x00};
    TxBuffer[0] = id;
    TxBuffer[2] = steps > 0 ? 1 : 0;
    TxBuffer[3] = speed >> 8;
    TxBuffer[4] = speed;
    TxBuffer[5] = acceleration;
    steps = std::abs(steps);
    TxBuffer[6] = steps >> 24;
    TxBuffer[7] = steps >> 16;
    TxBuffer[8] = steps >> 8;
    TxBuffer[9] = steps;
    HAL_UART_Transmit(huart, TxBuffer, std::size(TxBuffer), 500);
    HAL_UART_Receive(huart, RxBuffer, std::size(RxBuffer), 500);
}

bool Emm_V5::is_ok() {
    static uint8_t TxBuffer[3]{0x00, 0xA3, 0x6B};
    uint8_t RxBuffer[4];
    TxBuffer[0] = id;
    HAL_UART_Transmit(huart, TxBuffer, std::size(TxBuffer), 500);
    HAL_UART_Receive(huart, RxBuffer, std::size(RxBuffer), 500);
    if (RxBuffer[0] == id && RxBuffer[1] == TxBuffer[1]) {
        if (RxBuffer[2] & 0x02) return true;
        else return false;
    } else {
        return false;
    }
}

void Emm_V5::shut_down() {
    static uint8_t TxBuffer[5]{0x00, 0xFE, 0x98, 0x00, 0x6B};
    uint8_t RxBuffer[4]{0x00, 0x00, 0x00, 0x00};
    TxBuffer[0] = id;
    HAL_UART_Transmit(huart, TxBuffer, std::size(TxBuffer), 500);
    HAL_UART_Receive(huart, RxBuffer, std::size(RxBuffer), 500);
}

uint16_t Emm_V5::get_voltage() {
    static uint8_t TxBuffer[3]{0x00, 0x24, 0x6B};
    uint8_t RxBuffer[5]{0x00, 0x00, 0x00, 0x00, 0x00};
    TxBuffer[0] = id;
    HAL_UART_Transmit(huart, TxBuffer, std::size(TxBuffer), 500);
    HAL_UART_Receive(huart, RxBuffer, std::size(RxBuffer), 500);
    if (RxBuffer[0] == id && RxBuffer[1] == TxBuffer[1]) {
        uint16_t voltage = RxBuffer[2] << 8 | RxBuffer[3];
        return voltage;
    } else {
        return 0;
    }
}

uint16_t Emm_V5::get_current() {
    static uint8_t TxBuffer[3]{0x00, 0x27, 0x6B};
    uint8_t RxBuffer[5]{0x00, 0x00, 0x00, 0x00, 0x00};
    TxBuffer[0] = id;
    HAL_UART_Transmit(huart, TxBuffer, std::size(TxBuffer), 500);
    HAL_UART_Receive(huart, RxBuffer, std::size(RxBuffer), 500);
    if (RxBuffer[0] == id && RxBuffer[1] == TxBuffer[1]) {
        uint16_t current = RxBuffer[2] << 8 | RxBuffer[3];
        return current;
    } else {
        return 0;
    }
}

void Emm_V5::clear() {
    static uint8_t TxBuffer[4]{0x00, 0x0A, 0x6D, 0x6B};
    uint8_t RxBuffer[4]{0x00, 0x00, 0x00, 0x00};
    TxBuffer[0] = id;
    HAL_UART_Transmit(huart, TxBuffer, std::size(TxBuffer), 500);
    HAL_UART_Receive(huart, RxBuffer, std::size(RxBuffer), 500);
}

int64_t Emm_V5::get_pulses() {
    static uint8_t TxBuffer[3]{0x00, 0x33, 0x6B};
    uint8_t RxBuffer[8]{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    TxBuffer[0] = id;
    HAL_UART_Transmit(huart, TxBuffer, std::size(TxBuffer), 1000);
    HAL_UART_Receive(huart, RxBuffer, std::size(RxBuffer), 1000);
    if (RxBuffer[0] == id && RxBuffer[1] == TxBuffer[1]) {
        int64_t current = RxBuffer[3] << 24 | RxBuffer[4] << 16 | RxBuffer[5] << 8 | RxBuffer[6];
        if (RxBuffer[2] == 0) return current;
        else return -current;
    } else {
        return 0;
    }
}
