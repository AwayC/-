//
// Created by 26757 on 24-10-7.
//

#ifndef GONGCHUANG_COREXY_H
#define GONGCHUANG_COREXY_H

#include "Emm_V5.h"
#include "Public.h"

class CoreXY {
public:
    CoreXY() = delete;

    CoreXY(Emm_V5 *motor1, Emm_V5 *motor2)
            : Motor1(motor1), Motor2(motor2)
             {};

    ~CoreXY() = default;

    /**
     * @brief 复位
     * @return 如果执行成功,返回true
     * */
    bool reset();

    /**
     * @brief 设置速度
     * @return 如果执行成功,返回true
     * */
    bool speed(int32_t xSpeed, int32_t ySpeed, uint8_t acceleration = 200);

    bool is_busy();

    void IRQ();

    //XY轴的位置(脉冲数)
    int64_t xPosition{};
    int64_t yPosition{};
private:
    enum class status {
        IDLE,
        RESETING,
        CATCHING,
        MOVING,
    };

    void shut_down();

    void update_position();

    void set_speed(int32_t xSpeed, int32_t ySpeed, uint8_t acceleration = 200);

//    void steps(int64_t xSteps, int64_t ySteps, uint16_t speed, uint8_t acceleration = 200);

    Emm_V5 *Motor1;
    Emm_V5 *Motor2;
    status status{status::IDLE};
};

#endif //GONGCHUANG_COREXY_H
