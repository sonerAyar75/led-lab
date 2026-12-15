/* Core/Inc/main.h */
#ifndef MAIN_H
#define MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"

void Error_Handler(void);
void App_Run(void);          /* app.cpp icinde, C++ tarafinin giris noktasi */

#ifdef __cplusplus
}
#endif

#endif /* MAIN_H */
