#include <stdio.h>
#include <stdlib.h>
#include <MLV/MLV_all.h>
#include "../include/affiche_victoire.h"

/**
 * @file affiche_victoire.c
 * @brief Affichage de l'ecran de victoire.
 */

/**
 * @brief Affiche l'ecran de victoire et attend le clic du joueur.
 * @param niveau Numero du niveau termine.
 * @return 1 lorsque le joueur clique sur niveau suivant.
 */
int afficher_victoire()
{
    int x, y, longueur_bouton = 250, largeur_bouton = 80, centre_x = 760 / 2, bouton_x, bouton_y, largeur_texte, hauteur_texte, res = 0;

    MLV_Font *police;

    police = MLV_load_font("font/The_Bomb_Sound.ttf", 28);

    if (police == NULL) {
        printf("Erreur lors du chargement de la police\n");
        exit(EXIT_FAILLURE);
    }
    /* fond de la fenetre de couleur noir */
    MLV_clear_window(MLV_COLOR_BLACK);

    /* textes de victoire, niveau terminee et niveau suivant */
    MLV_get_size_of_text_with_font("VICTOIRE !", &largeur_texte, &hauteur_texte, police);

    MLV_draw_text_with_font(centre_x - largeur_texte / 2, 150, "VICTOIRE !", police, MLV_COLOR_GOLD);

    MLV_get_size_of_text_with_font("NIVEAU TERMINE", &largeur_texte, &hauteur_texte, police);

    MLV_draw_text_with_font(centre_x - largeur_texte / 2, 300, "NIVEAU TERMINE", police, MLV_COLOR_WHITE);

    /* btn niveau suivant */
    bouton_x = centre_x - longueur_bouton / 2;
    bouton_y = 450;

    MLV_draw_filled_rectangle(bouton_x, bouton_y, longueur_bouton, largeur_bouton, MLV_COLOR_FIREBRICK);

    MLV_get_size_of_text_with_font("NIVEAU SUIVANT", &largeur_texte, &hauteur_texte, police);

    MLV_draw_text_with_font(bouton_x + (longueur_bouton - largeur_texte) / 2, bouton_y + (largeur_bouton - hauteur_texte) / 2, "NIVEAU SUIVANT", police, MLV_COLOR_WHITE);

    /* actualisation de la fenetre */
    MLV_actualise_window();

    /* on recupere le clic de la souris et si le btn a ete cliquer on passe au niveau suivant */
    MLV_wait_mouse(&x, &y);

    if (x >= bouton_x && x <= bouton_x + longueur_bouton && y >= bouton_y && y <= bouton_y + largeur_bouton) {
        res = 1;
    }

    MLV_free_font(police); 

    return res;
}
