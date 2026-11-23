
#include <MLV/MLV_all.h>
#include "../include/menu.h"

int afficher_menu(){

    /* Recuperer les coordonnees du clic de la souris */
    int x, y;

    /* Par defaut le joueur n'a pas cliquer */
    int cliquer = 0;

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
    MLV_Font* police_titre = MLV_load_font("../font/The_Bomb_Sound.ttf", 50);
    MLV_Font* police_bouton = MLV_load_font("../font/The_Bomb_Sound.ttf", 20);

    /* Affichage du menu */
    MLV_clear_window(MLV_COLOR_BLACK);

    /* TITRE DU JEU  */

    MLV_get_size_of_text_with_font("BOMBERMAN", &largeur_texte, &hauteur_texte, police_titre);

    /* Pour centrer le titre du jeu */
    int titre_x = centre_x - largeur_texte / 2;
    int titre_y = bouton_y - 150;

    /* Affichage du titre du jeu */
    MLV_draw_text_with_font(titre_x, titre_y, "BOMBERMAN", police_titre, MLV_COLOR_GOLD);

    /* BOUTON NOUVELLE PARTIE  */

    /* Dessine le bouton jouer en faisant un rectangle rouge */
    MLV_draw_filled_rectangle(
        bouton_x,
        bouton_y,
        longeur_bonton,
        largeur_bouton,
        MLV_COLOR_FIREBRICK
    );

    /* On recupere la taille du texte nouvelle partie */
    MLV_get_size_of_text_with_font("NOUVELLE PARTIE", &largeur_texte, &hauteur_texte, police_bouton);

    /* Pour centrer le texte */
    int jouer_x = centre_x - largeur_texte / 2;
    int jouer_y = centre_y - hauteur_texte / 2;

    /* Afficher le texte */
    MLV_draw_text_with_font(jouer_x, jouer_y, "NOUVELLE PARTIE", police_bouton, MLV_COLOR_WHITE);

    /* Actualise la fenetre */
    MLV_actualise_window();

    /* Recupere les coordonnees du clique de la souris */
    MLV_wait_mouse(&x, &y);

    /* Verifie si le clique est dans le bouton */
    if (x >= bouton_x && x <= bouton_x + longeur_bonton && y >= bouton_y && y <= bouton_y + largeur_bouton ){
        cliquer = 1;
    }

    return cliquer;
}