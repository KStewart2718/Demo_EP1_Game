#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "constants.h"

class gameObject
{
    public:
        uint8_t xPos;
        uint8_t yPos;
        LCD_Char Char;

        gameObject();
        gameObject(LCD_Char chr);
        gameObject(uint8_t x, uint8_t y, LCD_Char chr);

        void move(uint8_t Dir);
};

#endif