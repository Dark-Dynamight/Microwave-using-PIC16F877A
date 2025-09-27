/*
 * File:   main.c
 * Author: Surya Narayana
 *
 * Created on 26 February, 2025, 11:20 AM
 */
#include <xc.h>
#include "clcd.h"
#include "main.h"
#include "microoven.h"
#include "matrix_keypad.h"
#include "timers.h"
#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

unsigned char operational_flag = POWER_ON_SCREEN;
unsigned char reset_flag = RESET_MODE;
extern unsigned char min,sec;

void init_config(void) 
{ 
    //config clcd
    init_clcd();
    init_matrix_keypad();
    //confif fan
    FAN_DDR =0;
    FAN =0;
    //config buzzer
    BUZZER_DDR=0; //Config buzzer pin as output
    BUZZER =0;
    //config timer
    init_timer2();
    PEIE =1;
    GIE =1;
}

void main(void) 
{
    unsigned char key;
    unsigned char start_mode =0;
    init_config();
    while (1) 
    {
        key = read_matrix_keypad(STATE);
        //Select mode based on key press, in screen
        if(operational_flag == MENU_SCREEN)
        {
            if(key == 1)
            {
                clear_screen();
                operational_flag = MICRO_MODE;
                start_mode =0;
                clcd_print("Power =900W",LINE2(0));
                __delay_ms(2000);
                clear_screen();
                reset_flag = RESET_MODE;
            }
            else if(key == 2)
            {
                clear_screen();
                start_mode =0;
                operational_flag = GRILL_MODE;
                reset_flag = RESET_MODE;
            }
            else if(key == 3)
            {
                clear_screen();
                start_mode =0;
                operational_flag = CONVECTION_MODE;
                reset_flag = RESET_MODE;
            }
            else if(key == 4)
            {
                clear_screen();
                operational_flag = START_MODE;
                start_mode =1;
                reset_flag = RESET_MODE;
            }
        }
        if(operational_flag == DISPLAY_TIME)
        {
            if(key == 4)
            {
                //increament cooking time by 30sec
                if(start_mode)
                {
                   sec=sec+30;
                   if(sec>59)
                   {
                       min++;
                       sec =sec -60;
                   }
                }
            }
            else if(key == 5)
            {
                operational_flag = PAUSE;
            }
            else if(key == 6)
            {
                operational_flag = STOP;
            }
        }
        else if(operational_flag == PAUSE)
        {
            //resume the micro wave
            if(key  == 4)
            {
                FAN = 1;
                TMR2ON = 1;
                operational_flag = DISPLAY_TIME;
            }
        }
        switch(operational_flag)
        {
            case POWER_ON_SCREEN:
                power_on_screen();//power on screen
                operational_flag = MENU_SCREEN;
                clear_screen();//to clear screen
                break;
            case MENU_SCREEN:
                display_menu_screen();
                break;
            case MICRO_MODE:
                //read the key based on key SET Time
                set_time(key, reset_flag);
                //turn ON micro Wave and display the time
                break;
            case DISPLAY_TIME:
                time_display();
                break;
            case PAUSE:
                //stop micro wave and also time
                FAN = 0;
                TMR2ON = 0;
                break;
            case STOP:
                //stop micro wave and also time
                FAN = 0;
                TMR2ON = 0;
                clear_screen();
                operational_flag = MENU_SCREEN;                
                break;
            case GRILL_MODE:
                set_time(key, reset_flag);                
                break;
            case CONVECTION_MODE:
                //set temperature, set time, display time
                set_temp(key, reset_flag);
                break;
            case START_MODE:
                //display time with 30sec as cooking time
                heat_food();
                break;
        }
        reset_flag = RESET_NOTHING;
    }
    
}
