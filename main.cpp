#include "mbed.h"
#include "LCD.h"
#include "ShiftOut.h"
#include <cstdlib>
#include <map>
#include <vector>
#include <ctime>
#include "constants.h"
#include "gameObject.h"
#include <stdint.h>

#define RAND_MAX 0x04

//led pins
DigitalOut blue_led(PB_10);
DigitalOut green_led(PC_7);
DigitalOut yellow_led(PA_9);
DigitalOut red_led(PA_8);
DigitalOut white_led(PB_14);

//digits on the 7 seg display, starting from 1 on the rhs
DigitalOut seg1(PB_12);
DigitalOut seg2(PB_11);
DigitalOut seg3(PB_1);
DigitalOut seg4(PA_4);

//button pins
DigitalIn button1(PD_8);
DigitalIn button2(PD_9);
InterruptIn button(PD_8);

//create shiftout object
ShiftOut shiftout(D13, D10, D12, D14, D11);

//lcd pins
LCD lcd(PC_5, PC_4, PA_10, PB_3, PB_5, PB_4, LCD16x2); // rs, en, d4-d7, LCD type

//hex values for digits 0-9 and decimal place
enum hex {
    ZERO = 0xFC,
    ONE = 0x60,
    TWO = 0xDA,
    THREE = 0xF2,
    FOUR = 0x66,
    FIVE = 0xB6,
    SIX = 0xBE,
    SEVEN = 0xE0,
    EIGHT = 0xFE,
    NINE = 0xE6,
    DP = 0x01
};

int const hexVals[] = {0xFC, 0x60, 0xDA, 0xF2, 0x66, 0xB6, 0xBE, 0xE0, 0xFE, 0xE6, 0x01} ;

std::vector<int> hexDigits(int num)
{   
    std::vector<int> digits ={0,0,0,0};
    digits[0]=  hexVals[num /1000 %10];
    digits[1] = hexVals[num /100 %10];
    digits[2] = hexVals[num /10 %10];
    digits[3] = hexVals[num % 10];
    return digits;
}

void waiting(){
    while (button1 == 0 && button2 == 0)
    {
        thread_sleep_for(50);
    }
}

void lights(){
    for (int i=0 ; i < 4 ; i++)
    {
        white_led.write(1);
        red_led.write(1);
        yellow_led.write(1);
        green_led.write(1);
        blue_led.write(1);

        thread_sleep_for(300);

        white_led.write(0);
        red_led.write(0);
        yellow_led.write(0);
        green_led.write(0);
        blue_led.write(0);

        thread_sleep_for(300);
    } 
}

Thread pongThread;

/*
    Custom LCD Characters
*/

uint8_t player[8] = {
  0b01110,
  0b11111,
  0b11000,
  0b11111,
  0b01110,
  0b01110,
  0b11011,
  0b11011,
};

uint8_t obstacle[8] = {
  0b00100,
  0b11111,
  0b00100,
  0b11111, 
  0b00100,
  0b11111,
  0b00100,
  0b00100,
};

uint8_t fog[8] = {
  0b11000,
  0b11010,
  0b11100,
  0b11001,
  0b11100,
  0b11001,
  0b10100,
  0b11000,
};


/*
    Objects
*/

gameObject Player(PLAYER_X, PLAYER_Y, PLAYER);
gameObject ObstacleOne(OBSTACLE_ONE_X, OBSTACLE_ONE_Y, OBSTACLE);
gameObject ObstacleTwo(OBSTACLE_TWO_X, OBSTACLE_TWO_Y, OBSTACLE);
gameObject ObstacleThree(OBSTACLE_THREE_X, OBSTACLE_THREE_Y, OBSTACLE);
gameObject FogOne(0, 0, FOG);
gameObject FogTwo(0, 1, FOG);

uint8_t lives;
uint16_t score = 0;
uint8_t delayValue = 0;
bool quitFlag = false;

void dodgeEm();
void ISR_Button();
void ISR_quitButton();
void loadCustomChars();
void welcomeScreen();
void gameInit();
void drawObject(gameObject *obj);
void moveObject(gameObject *obj, Direction dir, uint8_t dist);
bool twoCollisionCheck(gameObject *obj1, gameObject *obj2);
void lifeLoss();
bool endScreen();
void quit();

// 20 questions game
void Qs20()
{  
    
    lights();

    lcd.cls();
    lcd.printf("Pick an item    from the");
    thread_sleep_for(3000);

    lcd.cls();
    lcd.printf("electronics lab.");
    thread_sleep_for(3000);

    lcd.cls();
    lcd.printf("I will guess    your item in");
    thread_sleep_for(3000);

    lcd.cls();
    lcd.printf("less than 20    questions.");
    thread_sleep_for(3000);

    lcd.cls();

    lights();

    lcd.cls();
    lcd.printf("Question 1");
    thread_sleep_for(2000);

    lcd.cls();
    lcd.printf("Is it an        electrical item?");
    thread_sleep_for(3000);

    waiting();
    
    if (button1){
        lcd.cls();
        lcd.printf("Question 2");
        thread_sleep_for(2000);

        lcd.cls();
        lcd.printf("Is connected to mains");
        thread_sleep_for(2000);
        lcd.cls();
        lcd.printf(" electricity?");
 
        waiting();

        if (button1){
            lcd.cls();
            lcd.printf("Question 3");
            thread_sleep_for(2000);

            lcd.cls();
            lcd.printf("Does it have a  screen?");

            waiting();

            if (button1){
                lcd.cls();
                lcd.printf("Question 4");
                thread_sleep_for(2000);

                lcd.cls();
                lcd.printf("Does it have BNCconnectors?");

                waiting();

                if (button1){
                    lcd.cls();
                    lcd.printf("Question 5");
                    thread_sleep_for(2000);

                    lcd.cls();
                    lcd.printf("Does it have an Ext Trig");
                    thread_sleep_for(2000);
                    lcd.cls();
                    lcd.printf("channel?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("ANSWER:");
                        thread_sleep_for(2000);

                        lcd.cls();
                        lcd.printf("Is it an        oscilloscope?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("I WIN");
                            lights();
                        }

                        else if (button2){
                            lcd.cls();
                            lcd.printf("YOU WIN");
                            lights();
                        }
                    }        
                    
                    else if (button2){
                        lcd.cls();
                        lcd.printf("ANSWER:");
                        thread_sleep_for(2000);

                        lcd.cls();
                        lcd.printf("Is it a signal  generator?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("I WIN");
                            lights();
                        }

                        else if (button2){
                            lcd.cls();
                            lcd.printf("YOU WIN");
                            lights();
                        }
                   } 
                } 

                else if (button2){
                    lcd.cls();
                    lcd.printf("Question 5");
                    thread_sleep_for(2000);

                    lcd.cls();
                    lcd.printf("Can you use it  to acess the");
                    thread_sleep_for(2000);
                    lcd.cls();
                    lcd.printf("internet?");

                    waiting(); 
                    
                    if (button1){
                        lcd.cls();
                        lcd.printf("ANSWER:");
                        thread_sleep_for(2000);

                        lcd.cls();
                        lcd.printf("Is it a PC?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("I WIN");
                            lights();
                        }

                        else if (button2){
                            lcd.cls();
                            lcd.printf("YOU WIN");
                            lights();
                        }
                    }

                    else if (button2) {
                        lcd.cls();
                        lcd.printf("Does it have    three output");
                        thread_sleep_for(2000);
                        lcd.cls();
                        lcd.printf("channels?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("ANSWER:");
                            thread_sleep_for(2000);

                            lcd.cls();
                            lcd.printf("Is it a power   supply?");

                            waiting();

                            if (button1){
                                lcd.cls();
                                lcd.printf("I WIN");
                                lights();
                            }

                            else if (button2){
                                lcd.cls();
                                lcd.printf("YOU WIN");
                                lights();
                            }
                        }

                        else if (button2){
                            lcd.cls();
                            lcd.printf("ANSWER:");
                            thread_sleep_for(2000);

                            lcd.cls();
                            lcd.printf("Is it a         multimeter?");

                            waiting();

                            if (button1){
                                lcd.cls();
                                lcd.printf("I WIN");
                                lights();
                            }

                            else if (button2){
                                lcd.cls();
                                lcd.printf("YOU WIN");
                                lights();
                            }
                        } 
                    } 
                }  
            }

            else if (button2){
                lcd.cls();
                lcd.printf("Question 4");
                thread_sleep_for(2000);    

                lcd.cls();
                lcd.printf("Does it get hot?");

                waiting();

                if (button1){
                    lcd.cls();
                    lcd.printf("ANSWER:");
                    thread_sleep_for(2000);

                    lcd.cls();
                    lcd.printf("Is it a         soldering iron?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("I WIN");
                        lights();
                    }
                        
                    else if (button2){
                        lcd.cls();
                        lcd.printf("YOU WIN");
                        lights();
                    }
                }

                else if(button2){
                    lcd.cls();
                    lcd.printf("ANSWER:");
                    thread_sleep_for(2000);

                    lcd.cls();
                    lcd.printf("Is it the LEV?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("I WIN");
                        lights();
                    }
                        
                    else if (button2){
                        lcd.cls();
                        lcd.printf("YOU WIN");
                        lights();
                    }
                }
            }
        }
    
        else if (button2){
            lcd.cls();
            lcd.printf("Question 3");
            thread_sleep_for(2000);    

            lcd.cls();
            lcd.printf("Does it connect to a PC?");

            waiting();

            if (button1){
                lcd.cls();
                lcd.printf("Question 4");
                thread_sleep_for(2000);    

                lcd.cls();
                lcd.printf("Can you type on it?");

                waiting();

                if (button1){
                    
                    lcd.cls();
                    lcd.printf("ANSWER:");
                    thread_sleep_for(2000);

                    lcd.cls();
                    lcd.printf("Is it a keyboard?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("I WIN");
                        lights();
                    }
                        
                    else if (button2){
                        lcd.cls();
                        lcd.printf("YOU WIN");
                        lights();
                    }
                }

                else if (button2){

                    lcd.cls();
                    lcd.printf("ANSWER:");
                    thread_sleep_for(2000);

                    lcd.cls();
                    lcd.printf("Is it a mouse?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("I WIN");
                        lights();
                    }
                        
                    else if (button2){
                        lcd.cls();
                        lcd.printf("YOU WIN");
                        lights();
                    }
                }
            }    

            else if (button2){
                lcd.cls();
                lcd.printf("Question 4");
                thread_sleep_for(2000);    

                lcd.cls();
                lcd.printf("Is it used as a base on which");
                thread_sleep_for(2000);
                lcd.cls();
                lcd.printf("you build a     circuit?");

                waiting();

                if (button1){
                    lcd.cls();
                    lcd.printf("Question 5");
                    thread_sleep_for(2000);    

                    lcd.cls();
                    lcd.printf("Is it used to   build prototype");
                    thread_sleep_for(2000);
                    lcd.cls();
                    lcd.printf("circuits?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("ANSWER:");
                        thread_sleep_for(2000);

                        lcd.cls();
                        lcd.printf("Is it a         breadboard?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("I WIN");
                            lights();
                        }   
                        
                        else if (button2){
                            lcd.cls();
                            lcd.printf("YOU WIN");
                            lights();
                        }
                    }

                    else if (button2){
                        lcd.cls();
                        lcd.printf("ANSWER:");
                        thread_sleep_for(2000);

                        lcd.cls();
                        lcd.printf("Is it a PCB?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("I WIN");
                            lights();
                        }
                        
                        else if (button2){
                            lcd.cls();
                            lcd.printf("YOU WIN");
                            lights();
                        }
                    }
                }

                else if (button2){
                    lcd.cls();
                    lcd.printf("Question 5");
                    thread_sleep_for(2000);    

                    lcd.cls();
                    lcd.printf("Can you plug it directly into a");
                    thread_sleep_for(2000);
                    lcd.cls();
                    lcd.printf("breadboard?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("Question 6");
                        thread_sleep_for(2000);    

                        lcd.cls();
                        lcd.printf("Does it have    unidirectional");
                        thread_sleep_for(2000);
                        lcd.cls();
                        lcd.printf("current flow?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("Question 7");
                            thread_sleep_for(2000);    

                            lcd.cls();
                            lcd.printf("Does it emit    light?");

                            waiting();

                            if (button1){
                                lcd.cls();
                                lcd.printf("ANSWER:");
                                thread_sleep_for(2000);

                                lcd.cls();
                                lcd.printf("Is it an LED?");

                                waiting();

                                if (button1){
                                    lcd.cls();
                                    lcd.printf("I WIN");
                                    lights();
                                }
                        
                                else if (button2){
                                    lcd.cls();
                                    lcd.printf("YOU WIN");
                                    lights();
                                }
                            }

                            else if (button2){
                                lcd.cls();
                                lcd.printf("ANSWER:");
                                thread_sleep_for(2000);

                                lcd.cls();
                                lcd.printf("Is it a diode?");

                                waiting();

                                if (button1){
                                    lcd.cls();
                                    lcd.printf("I WIN");
                                    lights();
                                }
                        
                                else if (button2){
                                    lcd.cls();
                                    lcd.printf("YOU WIN");
                                    lights();
                                }
                            }
                        }

                        else if (button2){
                            lcd.cls();
                            lcd.printf("Question 7");
                            thread_sleep_for(2000);    

                            lcd.cls();
                            lcd.printf("Does it store   energy?");

                            waiting();

                            if (button1){
                                lcd.cls();
                                lcd.printf("ANSWER:");
                                thread_sleep_for(2000);

                                lcd.cls();
                                lcd.printf("Is it a         capacitor?");

                                waiting();

                                if (button1){
                                    lcd.cls();
                                    lcd.printf("I WIN");
                                    lights();
                                }
                        
                                else if (button2){
                                    lcd.cls();
                                    lcd.printf("YOU WIN");
                                    lights();
                                }
                            }

                            else if (button2){
                                lcd.cls();
                                lcd.printf("Question 8");
                                thread_sleep_for(2000);    

                                lcd.cls();
                                lcd.printf("Does it always  allow current   ");
                                thread_sleep_for(2000);
                                lcd.cls();
                                lcd.printf("flow?");

                                waiting();

                                if (button1){
                                    lcd.cls();
                                    lcd.printf("Question 7");
                                    thread_sleep_for(2000);    

                                    lcd.cls();
                                    lcd.printf("Does it have a  value indicated");
                                    thread_sleep_for(2000);
                                    lcd.cls();
                                    lcd.printf("by coloured     bands?");

                                    waiting();

                                    if (button1){
                                        lcd.cls();
                                        lcd.printf("ANSWER:");
                                        thread_sleep_for(2000);

                                        lcd.cls();
                                        lcd.printf("Is it a resistor?");

                                        waiting();

                                        if (button1){
                                            lcd.cls();
                                            lcd.printf("I WIN");
                                            lights();
                                        }
                        
                                        else if (button2){
                                            lcd.cls();
                                            lcd.printf("YOU WIN");
                                            lights();
                                        }
                                    }

                                    else if (button2){
                                        lcd.cls();
                                        lcd.printf("ANSWER:");
                                        thread_sleep_for(2000);

                                        lcd.cls();
                                        lcd.printf("Is it wires?");

                                        waiting();

                                        if (button1){
                                            lcd.cls();
                                            lcd.printf("I WIN");
                                            lights();
                                        }
                        
                                        else if (button2){
                                            lcd.cls();
                                            lcd.printf("YOU WIN");
                                            lights();
                                        }
                                    }
                                }

                                else if (button2){
                                    lcd.cls();
                                    lcd.printf("ANSWER:");
                                    thread_sleep_for(2000);

                                    lcd.cls();
                                    lcd.printf("Is it a switch?");

                                    waiting();

                                    if (button1){
                                        lcd.cls();
                                        lcd.printf("I WIN");
                                        lights();
                                    }
                        
                                    else if (button2){
                                        lcd.cls();
                                        lcd.printf("YOU WIN");
                                        lights();
                                    }   
                                }
                            }
                        }
                    }

                    else if (button2){
                        lcd.cls();
                        lcd.printf("Question 6");
                        thread_sleep_for(2000);    

                        lcd.cls();
                        lcd.printf("Can you plug it directly into an");
                        thread_sleep_for(2000);
                        lcd.cls();
                        lcd.printf("oscilloscope?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("ANSWER:");
                            thread_sleep_for(2000);

                            lcd.cls();
                            lcd.printf("Is it a scope   probe?");

                            waiting();

                            if (button1){
                                lcd.cls();
                                lcd.printf("I WIN");
                                lights();
                            }
                        
                            else if (button2){
                                lcd.cls();
                                lcd.printf("YOU WIN");
                                lights();
                            } 
                        }

                        else if (button2){
                            lcd.cls();
                            lcd.printf("Question 7");
                            thread_sleep_for(2000);    

                            lcd.cls();
                            lcd.printf("Could it be 10 m long?");

                            waiting();

                            if (button1){
                                lcd.cls();
                                lcd.printf("Question 8");
                                thread_sleep_for(2000);    

                                lcd.cls();
                                lcd.printf("Can we assume   that it has zero");
                                thread_sleep_for(2000);
                                lcd.cls();
                                lcd.printf("resistance?");

                                waiting();

                                if (button1){
                                    lcd.cls();
                                    lcd.printf("ANSWER:");
                                    thread_sleep_for(2000);

                                    lcd.cls();
                                    lcd.printf("Is it wires?");

                                    waiting();

                                    if (button1){
                                        lcd.cls();
                                        lcd.printf("I WIN");
                                        lights();
                                    }
                        
                                    else if (button2){
                                        lcd.cls();
                                        lcd.printf("YOU WIN");
                                        lights();
                                    }
                                }

                                else if (button2){
                                    lcd.cls();
                                    lcd.printf("ANSWER:");
                                    thread_sleep_for(2000);

                                    lcd.cls();
                                    lcd.printf("Is it transmission lines?");

                                    waiting();

                                    if (button1){
                                        lcd.cls();
                                        lcd.printf("I WIN");
                                        lights();
                                    }
                        
                                    else if (button2){
                                        lcd.cls();
                                        lcd.printf("YOU WIN");
                                        lights();
                                    }
                                }
                            }

                            else if (button2){
                                lcd.cls();
                                lcd.printf("Question 8");
                                thread_sleep_for(2000);    

                                lcd.cls();
                                lcd.printf("Can you program  it?");

                                waiting();

                                if (button1){
                                    lcd.cls();
                                    lcd.printf("ANSWER:");
                                    thread_sleep_for(2000);

                                    lcd.cls();
                                    lcd.printf("Is it a         microcontroller?");

                                    waiting();

                                    if (button1){
                                        lcd.cls();
                                        lcd.printf("I WIN");
                                        lights();
                                    }
                        
                                    else if (button2){
                                        lcd.cls();
                                        lcd.printf("YOU WIN");
                                        lights();
                                    }
                                }

                                else if (button2){
                                    lcd.cls();
                                    lcd.printf("ANSWER:");
                                    thread_sleep_for(2000);

                                    lcd.cls();
                                    lcd.printf("Is it a battery?");

                                    waiting();

                                    if (button1){
                                        lcd.cls();
                                        lcd.printf("I WIN");
                                        lights();
                                    }
                        
                                    else if (button2){
                                        lcd.cls();
                                        lcd.printf("YOU WIN");
                                        lights();
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }    
    }

    else if (button2){
        lcd.cls();
        lcd.printf("Question 2");
        thread_sleep_for(2000);

        lcd.cls();
        lcd.printf("Is it an item ofstationary?");

        waiting();

        if (button1){
            lcd.cls();
            lcd.printf("Question 3");
            thread_sleep_for(2000);

            lcd.cls();
            lcd.printf("Can you write   with it?");

            waiting();

            if (button1){
                lcd.cls();
                lcd.printf("ANSWER:");
                thread_sleep_for(2000);

                lcd.cls();
                lcd.printf("Is it a pen?");

                waiting();

                if (button1){
                    lcd.cls();
                    lcd.printf("I WIN");
                    lights();
                }
                        
                else if (button2){
                    lcd.cls();
                    lcd.printf("YOU WIN");
                    lights();
                }
            }

            else if (button2){
                lcd.cls();
                lcd.printf("Question 4");
                thread_sleep_for(2000);

                lcd.cls();
                lcd.printf("Is it used to   make");
                thread_sleep_for(2000);
                lcd.cls();
                lcd.printf("measurements?");


                waiting();

                if (button1){
                    lcd.cls();
                    lcd.printf("Question 5");
                    thread_sleep_for(2000);

                    lcd.cls();
                    lcd.printf("Is it used to   measure angles?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("ANSWER:");
                        thread_sleep_for(2000);

                        lcd.cls();
                        lcd.printf("Is it a         protractor?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("I WIN");
                            lights();
                        }
                        
                        else if (button2){
                            lcd.cls();
                            lcd.printf("YOU WIN");
                            lights();
                        }
                    }

                    else if (button2){
                        lcd.cls();
                        lcd.printf("ANSWER:");
                        thread_sleep_for(2000);

                        lcd.cls();
                        lcd.printf("Is it a ruler?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("I WIN");
                            lights();
                        }
                        
                        else if (button2){
                            lcd.cls();
                            lcd.printf("YOU WIN");
                            lights();
                        }
                    }
                }

                else if (button2){
                    lcd.cls();
                    lcd.printf("ANSWER:");
                    thread_sleep_for(2000);

                    lcd.cls();
                    lcd.printf("Is it paper?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("I WIN");
                        lights();
                    }
                        
                    else if (button2){
                        lcd.cls();
                        lcd.printf("YOU WIN");
                        lights();
                    }
                }
            }
        }

        else if (button2){
            lcd.cls();
            lcd.printf("Question 3");
            thread_sleep_for(2000);

            lcd.cls();
            lcd.printf("Do you sit on it?");

            waiting();

            if (button1){
                lcd.cls();
                lcd.printf("ANSWER:");
                thread_sleep_for(2000);

                lcd.cls();
                lcd.printf("Is it a stool?");

                waiting();

                if (button1){
                    lcd.cls();
                    lcd.printf("I WIN");
                    lights();
                }
                        
                else if (button2){
                    lcd.cls();
                    lcd.printf("YOU WIN");
                    lights();
                }
            }

            else if (button2){
                lcd.cls();
                lcd.printf("Question 4");
                thread_sleep_for(2000);

                lcd.cls();
                lcd.printf("Is it used to   connect");
                thread_sleep_for (2000);
                lcd.cls();
                lcd.printf("breadboards to a power supply?");

                waiting();

                if (button1){
                    lcd.cls();
                    lcd.printf("ANSWER:");
                    thread_sleep_for(2000);

                    lcd.cls();
                    lcd.printf("Is it a         breadboard");
                    thread_sleep_for(2000);
                    lcd.cls();
                    lcd.printf("module?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("I WIN");
                        lights();
                    }
                        
                    else if (button2){
                        lcd.cls();
                        lcd.printf("YOU WIN");
                        lights();
                    }
                }

                else if (button2){
                    lcd.cls();
                    lcd.printf("Question 5");
                    thread_sleep_for(2000);

                    lcd.cls();
                    lcd.printf("Can you store   things in it?");

                    waiting();

                    if (button1){
                        lcd.cls();
                        lcd.printf("ANSWER:");
                        thread_sleep_for(2000);

                        lcd.cls();
                        lcd.printf("Is it a         cupboard?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("I WIN");
                            lights();
                        }
                        
                        else if (button2){
                            lcd.cls();
                            lcd.printf("YOU WIN");
                            lights();
                        }
                    }

                    else if (button2){
                        lcd.cls();
                        lcd.printf("ANSWER:");
                        thread_sleep_for(2000);

                        lcd.cls();
                        lcd.printf("Is it a desk?");

                        waiting();

                        if (button1){
                            lcd.cls();
                            lcd.printf("I WIN");
                            lights();
                        }
                        
                        else if (button2){
                            lcd.cls();
                            lcd.printf("YOU WIN");
                            lights();
                        }
                    }
                }
            }
        }
    }
} 

void ISR_Button()
{
    if(Player.yPos)
    {
        Player.yPos = 0;
    }
    else
    {
        Player.yPos = 1;
    }
}  

void ISR_quitButton()
{
    quitFlag = true;
}

void loadCustomChars()
{
    lcd.create(PLAYER, player);
    lcd.create(OBSTACLE, obstacle);
    lcd.create(FOG, fog);
}

void welcomeScreen()
{
    lcd.cls();
    lcd.locate(3, 0);
    lcd.printf("DODGE 'EM!");
    thread_sleep_for(1000);
    lcd.locate(0, 1);
    lcd.printf("Start in: ");
    lcd.locate(10, 1);
    thread_sleep_for(1000);
    lcd.printf("3");
    lcd.locate(12, 1);
    thread_sleep_for(1000);
    lcd.printf("2");
    lcd.locate(14, 1);
    thread_sleep_for(1000);
    lcd.printf("1");
    thread_sleep_for(1000);
    lcd.cls();
    lcd.printf("GO!   GO!   GO! ");
    lcd.locate(0, 1);
    lcd.printf("   GO!   GO!    ");
    thread_sleep_for(1000);
}

void gameInit()
{
    lcd.cls();
    lives = 3;
    drawObject(&Player);
    drawObject(&ObstacleOne);
    lcd.character(Player.xPos, Player.yPos, PLAYER);
    lcd.character(ObstacleOne.xPos, ObstacleOne.yPos, OBSTACLE);
    lcd.character(0, 0, FOG);
    lcd.character(0, 1, FOG);
}

void drawObject(gameObject *obj)
{
    lcd.character(obj->xPos, obj->yPos, obj->Char);

    if(obj->Char == PLAYER)
    {
        if(obj->yPos)
        {
            lcd.locate(obj->xPos, obj->yPos - 1);
        }
        else
        {
            lcd.locate(obj->xPos, obj->yPos + 1);
        }
        
        lcd.printf(" ");
    }
}

void moveObject(gameObject *obj, Direction dir, uint8_t dist)
{
    /*
        If an object leaves the left side of the screen, reposition it off the right side of the screen.
        Condition for Obstacle movement and Score Counting
    */
    lcd.locate(obj->xPos, obj->yPos);
    lcd.printf(" ");

    if(obj->xPos < 1)
    {
        obj->xPos = 16;
        obj->yPos = rand() % 2;
        score++;
    }

    /*
        Moves an object in the stated direction the given distance
    */
    for(int i = 0; i < dist; i++)
    {
        switch(dir)
        {
            case UP:
                obj->yPos--;
                break;
            case DOWN:
                obj->yPos++;
                break;
            case LEFT:
                obj->xPos--;
                break;
            case RIGHT:
                obj->xPos++;
                break;
            default:
                break;
        }
    }
}

bool twoCollisionCheck(gameObject *obj1, gameObject *obj2)
{
    if(obj1->xPos == obj2->xPos && obj1->yPos == obj2->yPos)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void lifeLoss()
{
    uint8_t q = 0;
    uint8_t q_max;
    uint8_t death_x = Player.xPos;
    uint8_t death_y = Player.yPos;
    
    lives--;

    if(lives <= 0)
    {
        q_max = 5;
    }
    else
    {
        q_max = 2;
    }

    while(q < q_max)
    {
        lcd.locate(death_x, death_y);
        lcd.printf("X");

        thread_sleep_for(250);

        lcd.locate(death_x, death_y);
        lcd.printf(" ");

        thread_sleep_for(250);

        q++;
    }
}

bool endScreen()
{
    lcd.cls();

    lcd.printf("YOU LOSE!");
    thread_sleep_for(1000);
    lcd.locate(0, 1);
    lcd.printf("GOOD DAY SIR!");
    thread_sleep_for(3000);

    lcd.cls();
    lcd.locate(0, 0);
    lcd.printf("Try again?");

    lcd.locate(0, 1);
    lcd.printf("1: Yes");
    lcd.locate(10, 1);
    lcd.printf("2: No");

    while(1)
    {
        if(button1)
        {
            return true;
        }
        else if(button2)
        {
            return false;
        }
    }
}

void quit()
{
    lcd.cls();
    lcd.printf("Thanks for");
    lcd.locate(0, 1);
    lcd.printf("Playing!");

    while(1);
}

void DodgeEm(){
    button.rise(ISR_Button);

    srand(5);

    loadCustomChars();

    welcomeScreen();

    gameInit();

    thread_sleep_for(50);

    while(!quitFlag) 
    {
        drawObject(&Player);

        moveObject(&ObstacleOne, LEFT, 1);
        moveObject(&ObstacleTwo, LEFT, 1);
        moveObject(&ObstacleThree, LEFT, 1);

        drawObject(&ObstacleOne);
        drawObject(&ObstacleTwo);
        drawObject(&ObstacleThree);

        drawObject(&FogOne);
        drawObject(&FogTwo);

        if(twoCollisionCheck(&Player, &ObstacleOne) || twoCollisionCheck(&Player, &ObstacleTwo) || twoCollisionCheck(&Player, &ObstacleThree))
        {
            lifeLoss();
        }

        if(lives <= 0)
        {
            button.rise(NULL);

            if(endScreen())
            {
                DodgeEm();
             }
            else
            {
               quitFlag = true;
            }
        }

        thread_sleep_for(200);
    }

   
}

/*--------------------------------------------------------------------------------------------
  Enums for clearer code
---------------------------------------------------------------------------------------------*/

enum Chars : uint8_t
{
  LEFT_PADDLE,
  RIGHT_PADDLE,
  BALL,
};


/*
  Custom Character Data
*/

uint8_t LHSPaddleChar[8] = 
{
  0b00111,
  0b00111,
  0b00111,
  0b00111,
  0b00111,
  0b00111,
  0b00111,
  0b00111,
};

uint8_t RHSPaddleChar[8] =
{
  0b11100,
  0b11100,
  0b11100,
  0b11100,
  0b11100,
  0b11100,
  0b11100,
  0b11100,
};

uint8_t ballChar[8] =
{
  0b00000,
  0b00000,
  0b01110,
  0b11111,
  0b11111,
  0b01110,
  0b00000,
  0b00000,
};

/*
  Objects
*/

class gameObject2
{
    public:
    int8_t x_Pos;
    volatile int8_t y_Pos;
    Direction dir;

    gameObject2(){}

    gameObject2(Direction direct)
    {
        dir = direct;
    }
};

gameObject2 leftPaddle(LEFT);
gameObject2 rightPaddle(RIGHT);
gameObject2 ball;

/*
    Global Variables
*/
uint8_t leftScore = 0;
uint8_t rightScore = 0;
uint8_t maxScore = 3;

uint8_t ballDrawTicker = 0;
uint8_t delay_value = 80;
uint8_t ballDrawTickerLimit = delay_value % 9;

/*
    Function Declarations
*/

void ISR_Button2();
void loadCustomChars();
void welcomeScreen();
void gameInit();
void paddleAI();
void moveBall(gameObject2 *obj);
void drawBall(gameObject2 *obj);
void drawPaddle(gameObject2 *obj);
void collisionDetect(gameObject2 *obj1, gameObject2 *obj2);
void endGame();
void loadCustomChars2();
void welcomeScreen2();
void gameInit2();

void pongScoreThread()
{
    while(true)
    {
        std::vector<int> leftScoreDigits = hexDigits((int)leftScore);
        std::vector<int> rightScoreDigits = hexDigits((int)rightScore);

        int t1 = clock();
        int t2 = 0;

        while((t2 - t1)/CLOCKS_PER_SEC < 1)
        {
            seg4.write(0); 
            shiftout.writeByte(leftScoreDigits[2]);
            thread_sleep_for(1);
            seg4.write(1);

            seg3.write(0);
            shiftout.writeByte(leftScoreDigits[3]);
            thread_sleep_for(1);
            seg3.write(1); 

            seg2.write(0);
            shiftout.writeByte(rightScoreDigits[2]);
            thread_sleep_for(1);
            seg2.write(1);

            seg1.write(0);
            shiftout.writeByte(rightScoreDigits[3]);
            thread_sleep_for(1);
            seg1.write(1);

            shiftout.writeByte(0x00);
            thread_sleep_for(1);

            t2= clock(); 
        }
    }
}

// main() runs in its own thread in the OS
void badPong()
{
    button.fall(&ISR_Button2);
    srand(6/*seedPin.read()*/);
    loadCustomChars2();
    welcomeScreen2();
    gameInit2();

    pongThread.start(pongScoreThread);

    bool flag = true;

    while(flag) 
    {  

        if(leftScore >= maxScore || rightScore >= maxScore)
        {
            endGame();
            flag = false;
        }

        if(ballDrawTicker >= ballDrawTickerLimit)
        {
            ballDrawTicker = 0;
            
            if(!(rand() % 3))
            {
                paddleAI();    
            }

            moveBall(&ball);
            drawBall(&ball);
        }


        drawPaddle(&rightPaddle);
        drawPaddle(&leftPaddle);
        
        collisionDetect(&leftPaddle, &ball);
        collisionDetect(&rightPaddle, &ball);

        ballDrawTicker++;
        //ballDrawTickerLimit = 8;

        thread_sleep_for(delay_value);
    }
}

void ISR_Button2()
{
  if(leftPaddle.y_Pos)
  {
    leftPaddle.y_Pos--;
  }
  else 
  {
    leftPaddle.y_Pos++;
  }
}

void loadCustomChars2()
{
  lcd.create(LEFT_PADDLE, LHSPaddleChar);
  lcd.create(RIGHT_PADDLE, RHSPaddleChar);
  lcd.create(BALL, ballChar);
}

void welcomeScreen2()
{
  lcd.cls();
  lcd.locate(4, 0);
  lcd.printf("BAD PONG");
  thread_sleep_for(1000);
  lcd.locate(0, 1);
  lcd.printf("Start in:");
  lcd.locate(10, 1);
  thread_sleep_for(1000);
  lcd.printf("3 ");
  lcd.locate(12, 1);
  thread_sleep_for(1000);
  lcd.printf("2 ");
  lcd.locate(14, 1);
  thread_sleep_for(1000);
  lcd.printf("1");
  thread_sleep_for(1000);
  lcd.cls();
  lcd.printf("GO!   GO!   GO! ");
  lcd.locate(0, 1);
  lcd.printf("   GO!   GO!    ");
  thread_sleep_for(1000);
}

void gameInit2()
{
  leftPaddle.x_Pos = 1;
  leftPaddle.y_Pos = 1;

  rightPaddle.x_Pos = 14;
  rightPaddle.y_Pos = 0;

  ball.x_Pos = 8;
  ball.y_Pos = (rand() % 2);
  ball.dir = static_cast<Direction>((rand() % 2) + 2);

  leftScore = 0;
  rightScore = 0;
  delayValue = 80;

  lcd.cls();
}

void moveBall(gameObject2 *obj)
{
  switch(obj->dir)
  {
    case LEFT:
      obj->x_Pos--;

      if(obj->y_Pos)
      {
        obj->y_Pos--;
      }
      else 
      {
        obj->y_Pos++;
      }
      break;

    case RIGHT:
      obj->x_Pos++;

      if(obj->y_Pos)
      {
        obj->y_Pos--;
      }
      else 
      {
        obj->y_Pos++;
      }
      break;

    default:
      break;
  }

  if(obj->x_Pos < 0)
  {
    rightScore++;
    delayValue = 80;
    
    drawBall(&ball);
    obj->x_Pos = 8;
    obj->y_Pos = rand() % 2;
    obj->dir = static_cast<Direction>((rand() % 2) + 2);
    thread_sleep_for(1000);
  }
  if(obj-> x_Pos > 15)
  {
    leftScore++;
    delayValue = 80;
    
    drawBall(&ball);
    obj->x_Pos = 8;
    obj->y_Pos = rand() % 2;
    obj->dir = static_cast<Direction>((rand() % 2) + 2) ;
    thread_sleep_for(1000);
  }
}

void drawPaddle(gameObject2 *obj)
{
  
  if(obj->dir == LEFT)
  {
    lcd.character(obj->x_Pos, obj->y_Pos, LEFT_PADDLE);
  }
  else if(obj->dir == RIGHT)
  {
    lcd.character(obj->x_Pos, obj->y_Pos, RIGHT_PADDLE);
  }

  if(obj->y_Pos)
  {
    lcd.locate(obj->x_Pos, obj->y_Pos - 1);
    lcd.printf(" ");
  }
  else
  {
    lcd.locate(obj->x_Pos, obj->y_Pos + 1);
    lcd.printf(" ");
  }
}

void drawBall(gameObject2 *obj)
{
  lcd.character(obj->x_Pos, obj->y_Pos, BALL);

  switch(obj->dir)
  {
    case LEFT:
      if(obj->y_Pos)
      {
        lcd.locate(obj->x_Pos + 1, obj->y_Pos - 1);
        lcd.printf(" ");
      }
      else
      {
        lcd.locate(obj->x_Pos + 1, obj->y_Pos + 1);
        lcd.printf(" ");
      }
      break;
    case RIGHT:
      if(obj->y_Pos)
      {
        lcd.locate(obj->x_Pos - 1, obj->y_Pos - 1);
        lcd.printf(" ");
      }
      else
      {
        lcd.locate(obj->x_Pos - 1, obj->y_Pos + 1);
        lcd.printf(" ");
      }
      break;
    default:
      break;
  }
}

void paddleAI()
{
  if(rightPaddle.y_Pos)
  {
    rightPaddle.y_Pos--;
  }
  else 
  {
    rightPaddle.y_Pos++;
  }
}

void collisionDetect(gameObject2 *obj1, gameObject2 *obj2)
{
  switch (obj1->dir) 
  {
    case LEFT:
      if(obj1->y_Pos == obj2->y_Pos && obj1->x_Pos + 1 == obj2->x_Pos)
      {
        obj2->dir = RIGHT;
        /*delay_value = delay_value - 10;
        if(delay_value <= 20)
        {
            delay_value = 20;
        }*/
      }
      break;
    case RIGHT:
      if(obj1->y_Pos == obj2->y_Pos && obj1->x_Pos - 1 == obj2->x_Pos)
      {
        obj2->dir = LEFT;
       /* delay_value = delay_value - 10;
        if(delay_value <= 20)
        {
            delay_value = 20;
        }*/
      }
      break;
    default:
      break;
  }
}

void endGame()
{
  lcd.cls();

  if(leftScore > rightScore)
  {
    lcd.printf("YOU WIN!");
    thread_sleep_for(1500);
    lcd.locate(0, 1);
    lcd.printf("...yay, I guess?");
  }
  else
  {
    lcd.printf("YOU LOSE!");
    thread_sleep_for(1500);
    lcd.locate(0, 1);
    lcd.printf("GOOD DAY SIR!");
  }
  
  thread_sleep_for(3000);
}

int main(){
    white_led.write(1);
    red_led.write(1);
    yellow_led.write(1);
    green_led.write(1);
    blue_led.write(1);

    lcd.cls();
    lcd.printf("WELCOME");
    thread_sleep_for(2000);

    while(1){
        lcd.cls();
        thread_sleep_for(100);
        lcd.printf("Play 20 Qs?");
    // test comment
        waiting();

        if (button1 == true){

            white_led.write(0);
            red_led.write(0);
            yellow_led.write(0);
            green_led.write(0);
            blue_led.write(0);

            Qs20();
        }
        else if (button2 == true){
            
            lcd.cls();
            thread_sleep_for(100);
            lcd.printf("Play Dodge'Em?");

            waiting();

            if (button1 == true){

                white_led.write(0);
                red_led.write(0);
                yellow_led.write(0);
                green_led.write(0);
                blue_led.write(0);

                DodgeEm();
            }

            else if (button2 == true){

                lcd.cls();
                thread_sleep_for(100);
                lcd.printf("Play Bad Pong?");

                waiting();

                if (button1 == true){

                    white_led.write(0);
                    red_led.write(0);
                    yellow_led.write(0);
                    green_led.write(0);
                    blue_led.write(0);

                    badPong();
                }

                else if (button2 == true){}
            }
        }
    }}