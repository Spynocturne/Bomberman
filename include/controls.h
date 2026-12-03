#ifndef CONTROLS_H
#define CONTROLS_H

#include <MLV/MLV_all.h>

typedef enum {
    NONE,               /* Pas de touche pressé*/   
    UP,                 /* Fleche haut */
    DOWN,               /* Touche bas */
    RIGHT,              /* Touche droite */
    LEFT,               /* Touche gauche */
    SPACE,             /* Pose bombe ou valider */
    B,                  /* Poser une bombe puissante */
    N,                  /* Poser une bombe carrée */
    ESCAPE,             /*mettre le jeu en pause*/
    MOUSE_LEFT_CLICK,  /*souris pour le menu*/
    /* 2eme facon de bouger (ZQSD) */
    P2_UP,
    P2_DOWN,
    P2_RIGHT,
    P2_LEFT
} ToucheClavier;


MLV_Keyboard_button get_key_pressed(MLV_Button_state *state);

ToucheClavier convert_key_to_enum(MLV_Keyboard_button key);

/* Convertit la touche en entrée joueur 2 (ZQSD) */
ToucheClavier convert_key_to_enum_p2(MLV_Keyboard_button key);

/* Récupère l'événement pour les 2 joueurs simultanément */
void get_event_one_player(ToucheClavier *p1_key, ToucheClavier *p2_key,MLV_Button_state *state);

ToucheClavier get_event();

void clear_event();


#endif