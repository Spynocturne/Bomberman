#include <MLV/MLV_all.h>
#include "../include/commandes_partie.h"
#include "../include/gestion_bombe.h"

#define DELAI_DEPLACEMENT_FRAMES 10

void gerer_action(ToucheClavier touche, Grid *grille, Joueur *joueur){
    /* les touches space, b et n posent chacune un type de bombe */
    switch (touche) {
        case SPACE:
            poser_bombe(grille, joueur, joueur->p);
            break;
        case B:
            poser_bombe_puissante(grille, joueur, joueur->p);
            break;
        case N:
            poser_bombe_carre(grille, joueur, joueur->p);
            break;
        default:
            break;
    }
}

void gerer_deplacement(Grid *grille, Joueur *joueur, int *delai_deplacement, Animation_Joueur *animation){
    int deplacement_x = 0;
    int deplacement_y = 0;
    int deplacement_demande = 0;

    /* respecte le delai des deplacements (zqsd prio) */
    if (*delai_deplacement > 0) {
        (*delai_deplacement)--;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_UP) == MLV_PRESSED) {
        deplacement_y = -1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_DOWN) == MLV_PRESSED) {
        deplacement_y = 1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_LEFT) == MLV_PRESSED) {
        deplacement_x = -1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_RIGHT) == MLV_PRESSED) {
        deplacement_x = 1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_z) == MLV_PRESSED) {
        deplacement_y = -1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_s) == MLV_PRESSED) {
        deplacement_y = 1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_q) == MLV_PRESSED) {
        deplacement_x = -1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_d) == MLV_PRESSED) {
        deplacement_x = 1;
        deplacement_demande = 1;
    }

    if (deplacement_demande) {
        /* garde la position de depart pour l'animation */
        animation->depart_x = joueur->p.x * TAILLE_CASE;
        animation->depart_y = joueur->p.y * TAILLE_CASE;

        if (avancer_joueur(grille, joueur, deplacement_x, deplacement_y)) {
            animation->frame = 1;
            animation->active = 1;
        }

        *delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
    }
}