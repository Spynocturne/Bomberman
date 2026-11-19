#include <stdio.h>
#include <stdlib.h>
#include "control.h"
#include <MLV/MLV_all.h>

MLV_Keyboard_button get_key_pressed(){
    ToucheClavier touche=NONE; /*on initilise touche a NONE (qui est dans la structure ToucheClavier) si aucune touche n'a ete presser*/
    MLV_Button_state bouton; /*renvoie l'etat de la touche*/

    MLV_get_event(
        &touche
        NULL
        NULL
        NULL
        NULL
        NULL
        NULL
        NULL
        &bouton  
    );
    /*on recupere les actions fait dans la file mlv_get_event*/
    if(bouton==MLV_PRESSED){
        return touche;
    }
    else{
        return touche;
    }
    /*on verifie si la toucge a ete presser ou non, si c'est le cas alors on revoir la touche qui a ete enregister dans la file, sinon NONE*/
}

ToucheClavier convert_key_to_enum(MLV_Keyboard_button key){
    ToucheClavier touche;
    switch(key){
        case MLV_KEYBOARD_UP:
            touche->UP;
            break;
        case MLV_KEYBOARD_DOWN:
            touche->DOWN;
            break;
        case MLV_KEYBOARD_RIGHT:
            touche->RIGHT;
            break;
        case MLV_KEYBOARD_LEFT:
            touche->LEFT;
            break;
        case MLV_KEYBOARD_SPACE:
            touche->ESPACE;
            break;
        case MLV_KEYBOARD_KP_ENTER:
            touche->ENTER;
            break;
        default:
            touche->NONE;
    } 
    return touche; 
}
/*on compare les touches avec celle de mlv et on modifie la valeur de touche*/

ToucheClavier convert_key_to_enum2(MLV_Keyboard_button key){
    ToucheClavier touche;
    switch(key){
        case MLV_KEYBOARD_z:
            touche->P2_UP;
            break;
        case MLV_KEYBOARD_s:
            touche->P2_DOWN;
            break;
        case MLV_KEYBOARD_d:
            touche->P2_RIGHT;
            break;
        case MLV_KEYBOARD_q:
            touche->P2_LEFT;
        break;
        default:
            touche->NONE;
    }
    return touche;
}

void get_event_two_player(ToucheClavier *p1_key, ToucheClavier *p2_key){
    MLV_Button_state bouton;
    MLV_Keyboard_button key;
    MLV_Event event;
    *p1_key = NONE;
    *p2_key = NONE;
    
    event = MLV_get_event(
        &key
        NULL
        NULL
        NULL
        NULL
        NULL
        &bouton
        );
    if(event == MLV_KEY && bouton == MLV_PRESSED){
        *p1_key = convert_key_to_enum(key);
        *p2_key = convert_key_to_enum2(key);
    }
}
/*cette fonction permet de recupere les evenement des 2 joueurs silmultane*/