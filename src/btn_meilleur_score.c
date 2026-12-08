
#include <MLV/MLV_all.h>
#include "../include/btn_m_score.h"

/**
 * @file btn_meilleur_score.c
 * @brief Dessin du bouton d'acces au classement.
 */

/** @brief Dessine et centre le bouton « meilleurs scores ». */
void afficher_bouton_m_score(){

    /* 760 c'est la dimension de la fenetre et on divise par deux pour avoir le centre en x et y */
    int centre_x = 760 / 2;
    int centre_y = 760 / 2;

    /* dimensions du bouton */
    int longueur_bouton = 200;
    int largeur_bouton = 100;

    /* Les coordonnees du bouton */
    int bouton_x = centre_x - longueur_bouton / 2;
    int bouton_y = centre_y - largeur_bouton / 2 + 25;

    /* taille des textes */
    int largeur_texte, hauteur_texte, m_scores_x, m_scores_y;

    /* utilise la police bomb sound */
    MLV_Font* police_bouton = MLV_load_font("font/The_Bomb_Sound.ttf", 20);

    /* recupere la taille du texte meilleurs scores */
    MLV_get_size_of_text_with_font("MEILLEURS SCORES", &largeur_texte, &hauteur_texte, police_bouton);

    /* centre le texte */
    m_scores_x = bouton_x + (longueur_bouton - largeur_texte) / 2;
    m_scores_y = bouton_y + (largeur_bouton - hauteur_texte) / 2;

    /* dessine le bouton meilleurs scores en faisant un rectangle rouge */
    MLV_draw_filled_rectangle(bouton_x, bouton_y, longueur_bouton, largeur_bouton, MLV_COLOR_FIREBRICK);

    /* affiche le texte */
    MLV_draw_text_with_font(m_scores_x, m_scores_y, "MEILLEURS SCORES", police_bouton, MLV_COLOR_WHITE);

    MLV_free_font(police_bouton);
}
