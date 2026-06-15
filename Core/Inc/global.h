//
// Created by 24547 on 2026/6/11.
//

#ifndef GLUTTONOUS_SNAKE_GLOBAL_H
#define GLUTTONOUS_SNAKE_GLOBAL_H

#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include "oled.h"
#include "hyjk8.h"
#include "hwxk16.h"
#include "menu.h"
#include "mode.h"
#include "IR.h"
#include "snake.h"

extern OLED_TypeDef oled;
extern OLED_InitTypeDef OLED_InitStruct;
extern volatile uint8_t frame_ready;
extern volatile uint16_t pulse_buf[];

#endif //GLUTTONOUS_SNAKE_GLOBAL_H
