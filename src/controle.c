#include <stdio.h>
#include <stdlib.h>
#include "controle.h"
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
    )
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
    MLV_Button_state bouton;
    
}