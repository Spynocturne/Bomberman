#include <stdio.h>
#include <stdlib.>
#include <MLV/MLV_all.h>
#include "coordonnee.h"
#define CLAVIER_UP 

/* le mlv utilise est sense comprendre si le joueur joue avec les touches -><- up et down ou zqsd, et donc de rajouter +1 ou -1 dans la ligne x ou colonne y*/
int clavier (MLV_Keyboard_button t, position *x, position *y){
    &x = 0; /*faut mettre la position du jouer*/
    &y = 0;
    int res = 0;
    if((t==MLV_Keyboard_UP || t==MLV_Keyboard_z) && &y >=0){ 
        &y = &y -1;
        res = 1;
    }
    if((t==MLV_Keyboard_DOWN || t==MLV_Keyboard_button_s) && &y >= 0){
        &y = &y +1;
        res = 1;
    }
    if((t==MLV_Keyboard_RIGHT || t==MLV_Keyboard_button_d) && &x >= 0){
        &x = &x +1;
        res=1;
    }
    if((t==MLV_Keyboard_LEFT || t==MLV_Keyboard_q) && &x >= 0){
        &x = &x -1;
        res = 1;
    }
    /* if(t==MLV_Keyboard_SPACE){
       "placer la bomber"
    }
    */
    return res;
}

position mouvement(position*x, position*y){
    
}