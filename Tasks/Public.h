//
// Created by AWAY on 25-10-22.
//

#ifndef PUBLIC_H
#define PUBLIC_H

#include "main.h"
#include "cmsis_os.h"

#ifdef __cplusplus
extern "C" {
#endif

#define delay(ms) osDelay(ms)


extern osThreadId_t DefaultTaskHandle;
extern osThreadId_t KeyListenHandle;
extern osThreadId_t CtrlTaskHandle;
extern osThreadId_t OledTaskHandle;

extern void StartDefaultTask(void *argument);
extern void StartOledTask(void *argument);
extern void StartCtrlTask(void *argument);

extern volatile int SR04_dis;

#ifdef __cplusplus
};
#endif //__cplusplus

#endif //PUBLIC_H

