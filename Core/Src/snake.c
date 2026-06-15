#include "global.h"

int8_t snake_x[MAX_SNAKE_LEN];
int8_t snake_y[MAX_SNAKE_LEN];
int8_t snake_len = 0;
Direction direction;
int8_t food_x = 0;
int8_t food_y = 0;
uint8_t game_over = 0;

void Food_Generate(void) {
    uint8_t on_snake;
    do {
        on_snake = 0;
        food_x = rand() % 16;
        food_y = rand() % 8;
        for (int i = 0; i < snake_len; i++) {
            if (snake_x[i] == food_x && snake_y[i] == food_y) {
                on_snake = 1;
                break;
            }
        }
    }while(on_snake);
}

void Snake_Init(void) {
    snake_len = INIT_SNAKE_LEN;
    direction = RIGHT;
    game_over = 0;
    /* 蛇放在屏幕中间靠左，横着排 */
    snake_x[0] = 2;  snake_y[0] = 4;   // 头
    snake_x[1] = 1;  snake_y[1] = 4;
    snake_x[2] = 0;  snake_y[2] = 4;   // 尾
}

void Snake_Move(Direction dir) {
    for (int i = snake_len - 1; i > 0; i--) {
        snake_x[i] = snake_x[i - 1];
        snake_y[i] = snake_y[i - 1];
    }
    switch (dir) {
        case UP:
            snake_y[0]--;
            break;
        case DOWN:
            snake_y[0]++;
            break;
        case LEFT:
            snake_x[0]--;
            break;
        case RIGHT:
            snake_x[0]++;
            break;
            default: break;
    }
    //吃食物
    if (snake_x[0] == food_x && snake_y[0] == food_y) {
        snake_len++;
        Food_Generate();
    }
    //撞墙
    if (snake_x[0] < 0 || snake_x[0] > 15 || snake_y[0] < 0 || snake_y[0] > 7) {
        mode = MODE_MENU;
        game_over = 1;
    }
    //撞自己
    for (int i = 1; i < snake_len; i++) {
        if (snake_x[0] == snake_x[i] && snake_y[0] == snake_y[i]) {
            mode = MODE_MENU;
            game_over = 1;
        }
    }
}



