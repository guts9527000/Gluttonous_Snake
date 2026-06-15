#include "global.h"

uint16_t speed[] = {500, 300, 150};

void Menu_Start(void) {
    OLED_SetPen(&oled,PEN_COLOR_WHITE,1);
    OLED_SetBrush(&oled,PEN_COLOR_TRANSPARENT);
    if (game_over == 1) {
        OLED_SetFont(&oled,&hwxk16);
        OLED_SetCursor(&oled, 16,32);
        OLED_DrawString(&oled, "游戏结束");
    }
    else {
        OLED_SetFont(&oled,&hwxk16);
        OLED_SetCursor(&oled,32,16);
        OLED_DrawString(&oled, "贪吃蛇");

        OLED_SetFont(&oled,&hyjk8);
        OLED_SetCursor(&oled,32,40);
        OLED_DrawString(&oled, "难度");
        OLED_SetCursor(&oled,32,56);
        OLED_DrawString(&oled, "开始游戏");

        switch (game_level) {
            case 0:
                OLED_SetFont(&oled,&hyjk8);
                OLED_SetCursor(&oled,64,40);
                OLED_DrawString(&oled, "简单");
                break;
            case 1:
                OLED_SetFont(&oled,&hyjk8);
                OLED_SetCursor(&oled,64,40);
                OLED_DrawString(&oled, "中等");
                break;
            case 2:
                OLED_SetFont(&oled,&hyjk8);
                OLED_SetCursor(&oled,64,40);
                OLED_DrawString(&oled, "困难");
                break;
            default: break;
        }
        switch (game_switch) {
            case 0:
                OLED_SetPen(&oled, PEN_COLOR_WHITE, 6);
                OLED_SetCursor(&oled, 24, 38);
                OLED_DrawDot(&oled);
                break;
            case 1:
                OLED_SetPen(&oled, PEN_COLOR_WHITE, 6);
                OLED_SetCursor(&oled, 24, 54);
                OLED_DrawDot(&oled);
                break;
            default: break;
        }
    }
}

void Draw_Snake(void) {
    //x:5,y:3
    OLED_SetPen(&oled,PEN_COLOR_WHITE,1);
    OLED_SetBrush(&oled,PEN_COLOR_TRANSPARENT);
    /* 画边框：左上角(0,0) 宽128 高64 */
    OLED_SetCursor(&oled, 0, 0);
    OLED_DrawRect(&oled, 128, 64);
    /* 画 8x8 网格 */
    for (int x = 0; x <= 128; x += 8) {
        OLED_SetCursor(&oled, x, 0);
        OLED_DrawLine(&oled, x, 63);
    }
    for (int y = 0; y <= 64; y += 8) {
        OLED_SetCursor(&oled, 0, y);
        OLED_DrawLine(&oled, 127, y);
    }

    for (int i = 0; i < snake_len; i++) {
        OLED_SetPen(&oled, PEN_COLOR_WHITE, 6);
        OLED_SetCursor(&oled, snake_x[i] * 8, snake_y[i] * 8);
        OLED_DrawDot(&oled);
    }
}

void Draw_Food(void) {
    OLED_SetPen(&oled, PEN_COLOR_WHITE, 6);
    OLED_SetCursor(&oled, food_x * 8, food_y * 8);
    OLED_DrawDot(&oled);
}