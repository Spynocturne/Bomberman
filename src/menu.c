#include <MLV/MLV_all.h>
#include "../include/menu.h"
#include "../include/btn_nv_partie.h"
#include "../include/btn_chg_partie.h"
#include "../include/btn_m_score.h"
#include "../include/btn_quitter.h"

/**
 * @file menu.c
 * @brief Affichage du menu principal et interpretation de ses clics.
 */

/**
 * @brief Affiche les choix du menu principal et attend un clic de souris.
 * @return Choix correspondant au bouton selectionne, ou MENU_RIEN.
 */
choix_menu afficher_menu(){

    /* Recuperer les coordonnees du clic de la souris */
    int x, y;

    /* dimensions des boutons */
    int longueur_bouton = 200;
    int largeur_bouton = 100;

    /* 760 c'est la dimensions de la fenetre et on divise par deux pour avoir le centre en x et y */
    int centre_x = 760 / 2;
    int centre_y = 760 / 2;

    /* coordonnee des boutons */
    int bouton_x;
    int bouton_y;

    /* taille des textes */
    int largeur_texte;
    int hauteur_texte;

    /* utilise la police bomb sound */
    MLV_Font* police_titre = MLV_load_font("font/The_Bomb_Sound.ttf", 50);
    if (police_titre == NULL) {
        printf("Erreur lors du chargement de la police\n");
        return MENU_RIEN;
    }

    /* Affichage du menu */
    MLV_clear_window(MLV_COLOR_BLACK); /* couleur de fond du menu */

    /* TITRE DU JEU  */

    /* recupere la taille du titre du jeu */
    MLV_get_size_of_text_with_font("BOMBERMAN", &largeur_texte, &hauteur_texte, police_titre);

    /* Affichage du titre du jeu */
    MLV_draw_text_with_font(centre_x - largeur_texte / 2, 100, "BOMBERMAN", police_titre, MLV_COLOR_GOLD);

    /* BOUTON NOUVELLE PARTIE  */

    afficher_bouton_nv_partie();

    /* BOUTON CHARGER PARTIE */

    afficher_bouton_chg_partie();

    /* BOUTON MEILLEURS SCORES */

    afficher_bouton_m_score();

    /* BOUTON QUITTER */

    afficher_bouton_quitter();
        
    /* Actualise la fenetre */
    MLV_actualise_window();

    /* Recupere les coordonnees du clique de la souris */
    MLV_wait_mouse(&x, &y);

    /* coordonnee du centre */
    bouton_x = centre_x - longueur_bouton / 2;

    bouton_y = centre_y - largeur_bouton / 2 - 100;

    /* nouvelle partie */

    if (x >= bouton_x && x <= bouton_x + longueur_bouton &&
        y >= bouton_y && y <= bouton_y + largeur_bouton) {

        return MENU_NOUVELLE_PARTIE;
    }

    /* meilleurs scores */
    bouton_y = centre_y - largeur_bouton / 2 + 25;

    if (x >= bouton_x && x <= bouton_x + longueur_bouton &&
        y >= bouton_y && y <= bouton_y + largeur_bouton) {

        return MENU_MEILLEURS_SCORES;
    }

    /* Charger partie */
    bouton_y = centre_y - largeur_bouton / 2 + 150;

    if (x >= bouton_x && x <= bouton_x + longueur_bouton &&
        y >= bouton_y && y <= bouton_y + largeur_bouton) {

        return MENU_CHARGER_PARTIE;
    }

    /* Quitter */
    bouton_y = centre_y - largeur_bouton / 2 + 265;

     if (x >= bouton_x && x <= bouton_x + longueur_bouton &&
        y >= bouton_y && y <= bouton_y + largeur_bouton) {

        return MENU_QUITTER;
    }

    return MENU_RIEN;
}


