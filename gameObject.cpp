#include "gameObject.h"

gameObject::gameObject()
{
    xPos = 0;
    yPos = 0;
}

gameObject::gameObject(LCD_Char chr)
{
    Char = chr;
}

gameObject::gameObject(uint8_t x, uint8_t y, LCD_Char chr)
{
    xPos = x;
    yPos = y;
    Char = chr;
}

void gameObject::move(uint8_t Dir)
{
    switch(Dir)
    {
        case UP:
            yPos++;
            break;
        case DOWN:
            yPos--;
            break;
        case LEFT:
            xPos--;
            break;
        case RIGHT:
            xPos++;
            break;
        default:
            break;
    }
}