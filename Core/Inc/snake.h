//
// Created by 24547 on 2026/6/13.
//

#ifndef GLUTTONOUS_SNAKE_SNAKE_H
#define GLUTTONOUS_SNAKE_SNAKE_H

#define MAX_SNAKE_LEN 100
#define INIT_SNAKE_LEN 3

extern int8_t snake_x[MAX_SNAKE_LEN];
extern int8_t snake_y[MAX_SNAKE_LEN];
extern int8_t snake_len;
extern int8_t food_x;
extern int8_t food_y;
extern uint8_t game_over;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
}Direction;

extern Direction direction;

void Snake_Init(void);
void Snake_Move(Direction dir);
void Food_Generate(void);

#endif //GLUTTONOUS_SNAKE_SNAKE_H
