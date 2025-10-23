//
// Created by 26757 on 24-10-29.
//

#ifndef GONGCHUANG_MACHINE_H
#define GONGCHUANG_MACHINE_H

#include "CoreXY.h"

class Machine {
public:
    Machine() = delete;

    Machine(CoreXY &corexy, Emm_V5 *arm, Emm_V5 *claw) :
            corexy(corexy), arm(arm), claw(claw) {};

    CoreXY corexy;
private:
    Emm_V5 *arm;
    Emm_V5 *claw;
};

#endif //GONGCHUANG_MACHINE_H
