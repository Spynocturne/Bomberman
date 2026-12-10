#include <MLV/MLV_all.h>
#include "../include/btn_quitter.h"

/**
 * @file btn_quitter.c
 * @brief Dessin du bouton de sortie du jeu.
 */

/** @brief Dessine et centre le bouton « quitter ». */
void afficher_bouton_quitter(){

    /* 760 c'est la dimension de la fenetre et on divise par deux pour avoir le centre en x et y */
    int centre_x = 760 / 2;
    int centre_y = 760 / 2;

    /* Dimensions du bouton */
    int longueur_bouton = 200;
    int largeur_bouton = 100;

    /* Les coordonnees du bouton */
    int bouton_x = centre_x - longueur_bouton / 2;
    int bouton_y = centre_y - largeur_bouton / 2 + 265;

    /* taille des textes */
    int largeur_texte;
    int hauteur_texte;
    int quitter_x;
    int quitter_y;

    /* utilise la police bomb sound */
    MLV_Font* police_bouton = MLV_load_font("font/The_Bomb_Sound.ttf", 20);

    /* recupere la taille du texte quitter */
    MLV_get_size_of_text_with_font("QUITTER", &largeur_texte, &hauteur_texte, police_bouton);

    /* pour centrer le texte dans le bouton */
    quitter_x = bouton_x + (longueur_bouton - largeur_texte) / 2;
    quitter_y = bouton_y + (largeur_bouton - hauteur_texte) / 2;

    /* Dessiner le bouton quitter */
    MLV_draw_filled_rectangle(bouton_x, bouton_y, longueur_bouton, largeur_bouton, MLV_COLOR_FIREBRICK);

    /* Affiche le texte */
    MLV_draw_text_with_font(quitter_x, quitter_y, "QUITTER", police_bouton, MLV_COLOR_WHITE);

    MLV_free_font(police_bouton);
}
