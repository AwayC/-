//
// Created by 26757 on 24-10-7.
//

#include "CoreXY.h"

bool CoreXY::reset() {
    if (this->status != status::IDLE) {
        return false;
    } else {
        this->status = status::RESETING;
        return true;
    }
}

bool CoreXY::speed(int32_t xSpeed, int32_t ySpeed, uint8_t acceleration) {
    if (this->status != status::IDLE) {
        return false;
    } else {
        this->set_speed(xSpeed, ySpeed, acceleration);
//        this->status = status::MOVING;
        return true;
    }
}

//void CoreXY::steps(int64_t xSteps, int64_t ySteps, uint16_t speed, uint8_t acceleration) {
//    Motor1->steps(xSteps - ySteps, speed, acceleration);
//    delay(2);
//    Motor2->steps(xSteps + ySteps, speed, acceleration);
//    delay(2);
//}

bool CoreXY::is_busy() {
    return this->status != status::IDLE;
}

void CoreXY::IRQ() {
    this->update_position();    //不管怎样,先更新xy轴的位置
    switch (status) {
        case status::IDLE:
            break;
        case status::MOVING:
            status = status::IDLE;
            break;
        case status::RESETING:
            break;
        case status::CATCHING:
            break;
    }
}

void CoreXY::set_speed(int32_t xSpeed, int32_t ySpeed, uint8_t acceleration) {
    Motor1->set_speed(xSpeed - ySpeed, acceleration);
    Motor2->set_speed(xSpeed + ySpeed, acceleration);
}

void CoreXY::shut_down() {
    Motor1->shut_down();
    Motor2->shut_down();
}

void CoreXY::update_position() {
    int64_t motor1_pulses = Motor1->get_pulses();
    int64_t motor2_pulses = Motor2->get_pulses();
    xPosition = (motor1_pulses + motor2_pulses) / 2;
    yPosition = (-motor1_pulses + motor2_pulses) / 2;
}