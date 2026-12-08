
#include <MLV/MLV_all.h>
#include "../include/btn_nv_partie.h"

/**
 * @file btn_nv_partie.c
 * @brief Dessin du bouton de nouvelle partie.
 */

/** @brief Dessine et centre le bouton « nouvelle partie ». */
void afficher_bouton_nv_partie(){

    /* 760 c'est la dimension de la fenetre et on divise par deux pour avoir le centre en x et y */
    int centre_x = 760 / 2;
    int centre_y = 760 / 2;

    /* Dimensions du bouton */
    int longueur_bouton = 200;
    int largeur_bouton = 100;

    /* Les coordonnees du bouton */
    int bouton_x = centre_x - longueur_bouton / 2;
    int bouton_y = centre_y - largeur_bouton / 2 - 100;

    /* taille des textes */
    int largeur_texte;
    int hauteur_texte;
    int nv_partie_x;
    int nv_partie_y;

    /* utilise la police bomb sound */
    MLV_Font* police_bouton = MLV_load_font("font/The_Bomb_Sound.ttf", 20);

    /* recupere la taille du texte nouvelle partie */
    MLV_get_size_of_text_with_font("NOUVELLE PARTIE", &largeur_texte, &hauteur_texte, police_bouton);

    /* Pour centrer le texte dans le bouton */
    nv_partie_x = bouton_x + (longueur_bouton - largeur_texte) / 2;
    nv_partie_y = bouton_y + (largeur_bouton - hauteur_texte) / 2;

    /* BOUTON NOUVELLE PARTIE */

    /* Dessine le bouton nouvelle partie en faisant un rectangle rouge foncé */
    MLV_draw_filled_rectangle(bouton_x, bouton_y, longueur_bouton, largeur_bouton, MLV_COLOR_FIREBRICK);

    /* Affiche le texte */
    MLV_draw_text_with_font(nv_partie_x, nv_partie_y, "NOUVELLE PARTIE", police_bouton, MLV_COLOR_WHITE);

    MLV_free_font(police_bouton);
}
