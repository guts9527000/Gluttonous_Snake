#include "global.h"

uint8_t command = 0;

static uint8_t IR_Decode(void) {
    uint32_t data = 0;
    for (int i = 0; i < 32; i++) {
        //每对的第二个脉冲决定是0还是1
        uint16_t pulse = pulse_buf[2 + 2*i + 1];
        if (pulse > 1000) {
            data = (data << 1) | 1;
        }
        else {
            data = (data << 1) | 0;
        }
    }
    uint8_t cmd = (data >> 8) & 0xFF;
    uint8_t cmd_inv = data & 0xFF;
    if ((cmd + cmd_inv) == 0xFF) {
        return cmd;
    }
    return 0;
}

void IR_Process(void) {
    if (frame_ready) {
        frame_ready = 0;
        command = IR_Decode();
        switch (mode) {
            case MODE_MENU:
                switch (command) {
                case 0x18: {
                   game_switch++;
                    if (game_switch > 1) {
                        game_switch = 0;
                    }
                    break;
                }
                case 0x4A: {
                    game_switch--;
                    if (game_switch < 0) {
                        game_switch = 1;
                    }
                    break;
                }
                case 0x10: {
                    if (game_switch == 0) {
                        game_level--;
                        if (game_level < 0) {
                            game_level = 2;
                        }
                    }  break;
                }
                case 0x5A: {
                    if (game_switch == 0) {
                        game_level++;
                        if (game_level > 2) {
                            game_level = 0;
                        }
                    }  break;
                }
                case 0x38: {
                    if (game_over == 1) {
                        game_over = 0;
                        game_switch = 0;
                        Snake_Init();
                    }
                    if (game_switch == 1) {
                        Food_Generate();
                        Snake_Init();
                        mode = MODE_GAME;
                    }
                    break;
                }
                default: break;
                }

            case MODE_GAME:
                switch (command) {
                    case 0x18: {
                        if (direction != DOWN) direction = UP;
                        break;
                    }
                    case 0x4A: {
                        if (direction != UP) direction = DOWN;
                        break;
                    }
                    case 0x10: {
                        if (direction != RIGHT) direction = LEFT;
                        break;
                    }
                    case 0x5A: {
                        if (direction != LEFT) direction = RIGHT;
                        break;
                    }
                    default: break;
                }
                break;
            default:
                break;
        }
    }
}