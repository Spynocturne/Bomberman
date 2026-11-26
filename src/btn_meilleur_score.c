#include <MLV/MLV_all.h>
#include "../include/btn_m_score.h"

void afficher_bouton_m_score(){
    /* 760 c'est la dimensions de la fenetre et on divise par deux pour avoir le centre en x et y */
    int centre_x = 760 / 2;
    int centre_y = 760 / 2;

    /* Dimensions du bouton */
    int longeur_bonton = 200;
    int largeur_bouton = 100;

    /* Les coordonnees du bouton */
    int bouton_x = centre_x - longeur_bonton / 2;
    int bouton_y = centre_y - largeur_bouton / 2;

    /* taille des textes */
    int largeur_texte;
    int hauteur_texte;

    /* utilise la police bomb sound */
    MLV_Font* police_bouton = MLV_load_font("../font/The_Bomb_Sound.ttf", 20);

    /* Dessine le bouton meilleurs scores */
    MLV_draw_filled_rectangle(bouton_x, bouton_y + 25, longeur_bonton, largeur_bouton, MLV_COLOR_FIREBRICK);

    /* recupere la taille du texte meilleurs scores */
    MLV_get_size_of_text_with_font("MEILLEURS SCORES", &largeur_texte, &hauteur_texte, police_bouton);

    /* centre le texte */
    int m_scores_x = centre_x - largeur_texte / 2;
    int m_scores_y = centre_y - hauteur_texte / 2;

    /* Affiche le texte */
    MLV_draw_text_with_font(m_scores_x, m_scores_y + 25, "MEILLEURS SCORES", police_bouton, MLV_COLOR_WHITE);

    MLV_free_font(police_bouton);
}