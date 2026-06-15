//
// Created by 24547 on 2026/6/12.
//

#ifndef GLUTTONOUS_SNAKE_MODE_H
#define GLUTTONOUS_SNAKE_MODE_H

typedef enum {
    MODE_MENU,
    MODE_GAME
} Mode_Name;



typedef void (*Mode_Handler)(void);

typedef struct {
    Mode_Name name;
    Mode_Handler handler;
}Mode;

extern Mode_Name mode;
extern int8_t game_level;
extern int8_t game_switch;

void Mode_Process(void);

#endif //GLUTTONOUS_SNAKE_MODE_H
