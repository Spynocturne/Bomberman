
#include <MLV/MLV_all.h>
#include "../include/btn_chg_partie.h"

/**
 * @file btn_chg_partie.c
 * @brief Dessin du bouton de chargement d'une partie.
 */

/** @brief Dessine et centre le bouton « charger partie ». */
void afficher_bouton_chg_partie(){

    /* 760 c'est la dimension de la fenetre et on divise par deux pour avoir le centre en x et y */
    int centre_x = 760 / 2;
    int centre_y = 760 / 2;

    /* Dimensions du bouton */
    int longueur_bouton = 200;
    int largeur_bouton = 100;

    /* Les coordonnees du bouton */
    int bouton_x = centre_x - longueur_bouton / 2;
    int bouton_y = centre_y - largeur_bouton / 2 + 150;

    /* taille des textes */
    int largeur_texte;
    int hauteur_texte;
    int chg_partie_x;
    int chg_partie_y;

    /* utilise la police bomb sound */
    MLV_Font* police_bouton = MLV_load_font("font/The_Bomb_Sound.ttf", 20);

    /* recupere la taille du texte charger partie */
    MLV_get_size_of_text_with_font("CHARGER PARTIE", &largeur_texte, &hauteur_texte, police_bouton);

    /* pour centrer le texte dans le bouton */
    chg_partie_x = bouton_x + (longueur_bouton - largeur_texte) / 2;
    chg_partie_y = bouton_y + (largeur_bouton - hauteur_texte) / 2;

    /* BOUTON CHARGER PARTIE */

    /* dessine le bouton charger partie en faisant un rectangle rouge foncé */
    MLV_draw_filled_rectangle(bouton_x, bouton_y, longueur_bouton, largeur_bouton, MLV_COLOR_FIREBRICK);

    /* affiche le texte */
    MLV_draw_text_with_font(chg_partie_x, chg_partie_y, "CHARGER PARTIE", police_bouton, MLV_COLOR_WHITE);

    MLV_free_font(police_bouton);
}

    
