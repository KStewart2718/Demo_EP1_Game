#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <cstdint>
#include <stdint.h>

#define PLAYER_X 3
#define PLAYER_Y 1
#define OBSTACLE_ONE_X 12
#define OBSTACLE_ONE_Y 1
#define OBSTACLE_TWO_X 16 
#define OBSTACLE_TWO_Y 0
#define OBSTACLE_THREE_X 20
#define OBSTACLE_THREE_Y 1

enum Rows : uint8_t
{
    TOPROW,
    BOTTOMROW
};

typedef enum dodgeChars : uint8_t
{
    PLAYER,
    OBSTACLE,
    FOG,
    DEATH,
} LCD_Char;

enum Coords : uint8_t
{
    X,
    Y,
};

typedef enum Direction : uint8_t
{
    UP,
    DOWN,
    LEFT,
    RIGHT,
} Direction;

#endif