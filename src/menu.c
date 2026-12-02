#include <MLV/MLV_all.h>
#include "../include/menu.h"
#include "../include/btn_nv_partie.h"
#include "../include/btn_chg_partie.h"
#include "../include/btn_m_score.h"
#include "../include/btn_quitter.h"

choix_menu afficher_menu(){

    /* Recuperer les coordonnees du clic de la souris */
    int x, y;

    /* 760 c'est la dimensions de la fenetre et on divise par deux pour avoir le centre en x et y */
    int centre_x = 760 / 2;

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

    /* Nouvelle partie */
    if (x >= 280 && x <= 480 && y >= 230 && y <= 330) {
        return MENU_NOUVELLE_PARTIE;
    }

    /* Meilleurs scores */
    if (x >= 280 && x <= 480 && y >= 405 && y <= 505) {
        return MENU_MEILLEURS_SCORES;
    }

    /* Charger partie */
    if (x >= 280 && x <= 480 && y >= 530 && y <= 630) {
        return MENU_CHARGER_PARTIE;
    }

    /* Quitter */
    if (x >= 280 && x <= 480 && y >= 645 && y <= 745) {
        return MENU_QUITTER;
    }

    return MENU_RIEN;
}