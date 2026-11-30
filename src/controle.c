#include <stdio.h>
#include <stdlib.h>
#include "../include/controls.h"
#include <MLV/MLV_all.h>

MLV_Keyboard_button get_key_pressed(){
    MLV_Keyboard_button keyboard;
    MLV_Button_state state; /*renvoie l'etat de la touche*/

    MLV_get_event(
        &keyboard,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &state
    );
    /*on recupere les actions fait dans la file mlv_get_event*/
    if(state==MLV_PRESSED){
        return keyboard;
    }
    else{
        return MLV_KEYBOARD_NONE;
    }
    /*on verifie si la toucge a ete presser ou non, si c'est le cas alors on revoir la touche qui a ete enregister dans la file, sinon NONE*/
}

ToucheClavier convert_key_to_enum(MLV_Keyboard_button key){
    ToucheClavier touche = NONE;
    switch (key) {
    case MLV_KEYBOARD_UP:
        touche=UP;
        break;
    case MLV_KEYBOARD_DOWN:
        touche=DOWN;
        break;
    case MLV_KEYBOARD_RIGHT:
        touche=RIGHT;
        break;
    case MLV_KEYBOARD_LEFT:
        touche=LEFT;
        break;
    case MLV_KEYBOARD_SPACE:
        touche=SPACE;
        break;
    case MLV_KEYBOARD_KP_ENTER:
        touche=ENTER;
        break;
    case MLV_KEYBOARD_b:
        touche=B;
        break;
    case MLV_KEYBOARD_ESCAPE:
        touche=ESCAPE;
        break;
    default:
        break;
    } 
    return touche; 
}
/*on compare les touches avec celle de mlv et on modifie la valeur de touche*/

ToucheClavier convert_key_to_enum2(MLV_Keyboard_button keyboard){
    ToucheClavier touche = NONE;
    switch(keyboard){
    case MLV_KEYBOARD_z:
        touche=P2_UP;
        break;
    case MLV_KEYBOARD_s:
        touche=P2_DOWN;
        break;
    case MLV_KEYBOARD_d:
        touche=P2_RIGHT;
        break;
    case MLV_KEYBOARD_q:
        touche=P2_LEFT;
        break;
    case MLV_KEYBOARD_p:
        touche=P;
        break;
    default:
        break;
    }
    return touche;
}


void get_event_one_player(ToucheClavier *p1_key, ToucheClavier *p2_key){ /* p1 touche zqsd et p2 touche fleches */
    MLV_Button_state state;
    MLV_Keyboard_button keyboard;
    MLV_Event event;
    *p1_key = NONE;
    *p2_key = NONE;
    
    event = MLV_get_event(
        &keyboard,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &state
        );
    if(event == MLV_KEY && state == MLV_PRESSED){
        *p1_key = convert_key_to_enum(keyboard);
        *p2_key = convert_key_to_enum2(keyboard);
    }
}

ToucheClavier get_event(){
    MLV_Keyboard_button keyboard;
    MLV_Mouse_button mouse_button;
    MLV_Button_state state;
    MLV_Event event;

    event = MLV_get_event(
        &keyboard,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &mouse_button,
        &state
        );
    if (event == MLV_KEY && state == MLV_PRESSED) {
        return convert_key_to_enum(keyboard);
    }
    else if(event == MLV_MOUSE_BUTTON && state == MLV_PRESSED && mouse_button == MLV_BUTTON_LEFT){
        return MOUSE_LEFT_CLICK;
    }
    return NONE;
}

void clear_event() {
    MLV_Keyboard_button key;

    while (
        MLV_get_event (
        &key, 
        NULL, 
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    ) != MLV_NONE) {
        ;
    }
}

/*cette fonction permet de recupere les evenement des 2 joueurs simultanement*/