#include <MLV/MLV_all.h>
#include "../include/btn_nv_partie.h"

void afficher_bouton_nv_partie(){
    
    /* 760 c'est la dimensions de la fenetre et on divise par deux pour avoir le centre en x et y */
    int centre_x = 760 / 2;
    int centre_y = 760 / 2;

    /* Dimensions du bouton */
    int longeur_bonton = 200;
    int largeur_bouton = 100;

    /* Les coordonnees du bouton */
    int bouton_x = centre_x - longeur_bonton / 2;
    int bouton_y = centre_y - largeur_bouton / 2 - 100;

    /* taille des textes */
    int largeur_texte;
    int hauteur_texte;

    /* utilise la police bomb sound */
    MLV_Font* police_bouton = MLV_load_font("../font/The_Bomb_Sound.ttf", 20);

    /* BOUTON NOUVELLE PARTIE  */

    /* Dessine le bouton nouvelle partie en faisant un rectangle rouge foncé */
    MLV_draw_filled_rectangle(bouton_x, bouton_y, longeur_bonton, largeur_bouton, MLV_COLOR_FIREBRICK);

    /* recupere la taille du texte nouvelle partie */
    MLV_get_size_of_text_with_font("NOUVELLE PARTIE", &largeur_texte, &hauteur_texte, police_bouton);

    /* Pour centrer le texte */
    int nv_partie_x = centre_x - largeur_texte / 2;
    int nv_partie_y = centre_y - hauteur_texte / 2 - 100;

    /* Affiche le texte */
    MLV_draw_text_with_font(nv_partie_x, nv_partie_y, "NOUVELLE PARTIE", police_bouton, MLV_COLOR_WHITE);

    MLV_free_font(police_bouton);
}