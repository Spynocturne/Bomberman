#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/menu_pause.h"

/**
 * @file menu_pause.c
 * @brief Rendu et gestion du menu de pause.
 */

/**
 * @brief Affiche les actions de pause et retourne celle selectionnee.
 * @param message Message optionnel affiche dans le menu.
 * @return Action choisie par le joueur.
 */
choix_pause afficher_menu_pause(char *message)
{
    /* Coordonnees de la souris */
    int x;
    int y;

    /* Dimensions des boutons */
    int longueur_bouton = 200;
    int largeur_bouton = 80;

    /* Centre de la fenetre */
    int centre_x = 760 / 2;

    /* Coordonnees des boutons */
    int bouton_x;
    int bouton_y;

    /* Taille des textes */
    int largeur_texte;
    int hauteur_texte;

    /* Police */
    MLV_Font *police;

    /* Chargement de la police */
    police = MLV_load_font("font/The_Bomb_Sound.ttf", 28);

    if (police == NULL) {
        printf("Erreur lors du chargement de la police\n");
        return PAUSE_REPRENDRE;
    }

    /* Affichage du menu pause */
    MLV_clear_window(MLV_COLOR_BLACK);

    /* Texte PAUSE */
    MLV_get_size_of_text_with_font("PAUSE", &largeur_texte, &hauteur_texte, police);

    MLV_draw_text_with_font(centre_x - largeur_texte / 2, 100, "PAUSE", police, MLV_COLOR_GOLD);

    bouton_x = centre_x - longueur_bouton / 2;

    /* BOUTON REPRENDRE */
    bouton_y = 200;

    MLV_draw_filled_rectangle(bouton_x, bouton_y, longueur_bouton, largeur_bouton, MLV_COLOR_FIREBRICK);

    MLV_get_size_of_text_with_font("Reprendre", &largeur_texte, &hauteur_texte, police);

    MLV_draw_text_with_font(bouton_x + (longueur_bouton - largeur_texte) / 2, bouton_y + (largeur_bouton - hauteur_texte) / 2, "Reprendre", police, MLV_COLOR_WHITE);

    /* BOUTON SAUVEGARDER */
    bouton_y = 310;

    MLV_draw_filled_rectangle(bouton_x, bouton_y, longueur_bouton, largeur_bouton, MLV_COLOR_FIREBRICK);

    MLV_get_size_of_text_with_font("Sauvegarder", &largeur_texte, &hauteur_texte, police);

    MLV_draw_text_with_font(bouton_x + (longueur_bouton - largeur_texte) / 2, bouton_y + (largeur_bouton - hauteur_texte) / 2, "Sauvegarder", police, MLV_COLOR_WHITE);

    /* BOUTON CHARGER PARTIE */
    bouton_y = 420;

    MLV_draw_filled_rectangle(bouton_x, bouton_y, longueur_bouton, largeur_bouton, MLV_COLOR_FIREBRICK);

    MLV_get_size_of_text_with_font("Charger partie", &largeur_texte, &hauteur_texte, police);

    MLV_draw_text_with_font(bouton_x + (longueur_bouton - largeur_texte) / 2, bouton_y + (largeur_bouton - hauteur_texte) / 2, "Charger partie", police, MLV_COLOR_WHITE);

    /* BOUTON MENU PRINCIPAL */
    bouton_y = 530;

    MLV_draw_filled_rectangle(bouton_x, bouton_y, longueur_bouton, largeur_bouton, MLV_COLOR_FIREBRICK);

    MLV_get_size_of_text_with_font("Menu principal", &largeur_texte, &hauteur_texte, police);

    MLV_draw_text_with_font(bouton_x + (longueur_bouton - largeur_texte) / 2, bouton_y + (largeur_bouton - hauteur_texte) / 2, "Menu principal", police, MLV_COLOR_WHITE);

    /* Affichage du message ex : partie sauvegarder */
    if (message != NULL) {
        MLV_draw_text(120, 650, message, MLV_COLOR_WHITE);
    }

    /* Actualisation de la fenetre */
    MLV_actualise_window();

    /* Recuperation du clic de la souris */
    MLV_wait_mouse(&x, &y);

    /* BOUTON REPRENDRE */
    bouton_y = 200;

    if (x >= bouton_x && x <= bouton_x + longueur_bouton && y >= bouton_y && y <= bouton_y + largeur_bouton) {

        MLV_free_font(police);
        return PAUSE_REPRENDRE;
    }

    /* BOUTON SAUVEGARDER */
    bouton_y = 310;

    if (x >= bouton_x && x <= bouton_x + longueur_bouton && y >= bouton_y && y <= bouton_y + largeur_bouton) {

        MLV_free_font(police);
        return PAUSE_SAUVEGARDER;
    }

    /* BOUTON CHARGER PARTIE */
    bouton_y = 420;

    if (x >= bouton_x && x <= bouton_x + longueur_bouton && y >= bouton_y && y <= bouton_y + largeur_bouton) {

        MLV_free_font(police);
        return PAUSE_CHARGER;
    }

    /* BOUTON MENU PRINCIPAL */
    bouton_y = 530;

    if (x >= bouton_x && x <= bouton_x + longueur_bouton && y >= bouton_y && y <= bouton_y + largeur_bouton) {

        MLV_free_font(police);
        return PAUSE_MENU_PRINCIPAL;
    }

    MLV_free_font(police);

    return PAUSE_REPRENDRE;
}
