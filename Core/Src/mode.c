#include "global.h"

Mode_Name mode = MODE_MENU;
int8_t game_level = 0;
int8_t game_switch = 0;

static void Mode_Menu(void) {
    OLED_Clear(&oled);
    IR_Process();
    Menu_Start();
    OLED_SendBuffer(&oled);
}

static void Mode_Game(void) {
    IR_Process();
    Snake_Move(direction);
    OLED_Clear(&oled);
    Draw_Food();
    Draw_Snake();
    OLED_SendBuffer(&oled);
    HAL_Delay(speed[game_level]);
}

void Mode_Process(void) {
    switch (mode) {
        case MODE_MENU:
            Mode_Menu();
            break;
        case MODE_GAME:
            Mode_Game();
            break;
        default:
            break;
    }
}