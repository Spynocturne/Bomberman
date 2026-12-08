#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/fin_partie.h"

/**
 * @file fin_partie.c
 * @brief Affichage des ecrans de victoire et de defaite.
 */

/**
 * @brief Affiche l'ecran de victoire et attend le clic sur le bouton suivant.
 * @param niveau Numero du niveau termine (non utilise par le rendu actuel).
 * @return 1 apres le clic sur le bouton de continuation.
 */
int afficher_victoire(int niveau)
{
    MLV_Font *police_titre;
    MLV_Font *police_texte;
    int largeur;
    int hauteur;
    int x;
    int y;
    int resultat;
    int bouton_x;
    int bouton_y;
    int bouton_largeur;
    int bouton_hauteur;

    resultat = 0;

    bouton_x = 280;
    bouton_y = 500;
    bouton_largeur = 200;
    bouton_hauteur = 60;

    police_titre = MLV_load_font("font/The_Bomb_Sound.ttf", 55);
    police_texte = MLV_load_font("font/The_Bomb_Sound.ttf", 30);

    MLV_clear_window(MLV_COLOR_BLACK);

    if (police_titre != NULL && police_texte != NULL) {

        MLV_get_size_of_text_with_font(
            "VICTOIRE !", &largeur, &hauteur, police_titre
        );

        MLV_draw_text_with_font(
            380 - largeur / 2, 200,
            "VICTOIRE !", police_titre, MLV_COLOR_GOLD
        );

        MLV_draw_text_with_font(
            250, 330,
            "Niveau termine !", police_texte, MLV_COLOR_WHITE
        );

        MLV_draw_filled_rectangle(
            bouton_x, bouton_y,
            bouton_largeur, bouton_hauteur,
            MLV_COLOR_GREEN
        );

        MLV_get_size_of_text_with_font(
            "NIVEAU SUIVANT", &largeur, &hauteur, police_texte
        );

        MLV_draw_text_with_font(
            bouton_x + (bouton_largeur - largeur) / 2,
            bouton_y + (bouton_hauteur - hauteur) / 2,
            "NIVEAU SUIVANT",
            police_texte,
            MLV_COLOR_BLACK
        );
    }

    MLV_actualise_window();

    while (resultat == 0) {

        MLV_wait_mouse(&x, &y);

        if (x >= bouton_x && x <= bouton_x + bouton_largeur &&
            y >= bouton_y && y <= bouton_y + bouton_hauteur) {

            resultat = 1;
        }
    }

    if (police_titre != NULL) {
        MLV_free_font(police_titre);
    }

    if (police_texte != NULL) {
        MLV_free_font(police_texte);
    }

    return resultat;
}


/** @brief Affiche l'ecran de defaite et attend un clic pour continuer.
 *  @param score Score final (non affiche par le rendu actuel).
 */
void afficher_defaite(int score)
{
    MLV_Font *police_titre;
    MLV_Font *police_texte;
    int largeur;
    int hauteur;

    police_titre = MLV_load_font("font/The_Bomb_Sound.ttf", 55);
    police_texte = MLV_load_font("font/The_Bomb_Sound.ttf", 30);

    MLV_clear_window(MLV_COLOR_BLACK);

    if (police_titre != NULL && police_texte != NULL) {

        MLV_get_size_of_text_with_font(
            "GAME OVER", &largeur, &hauteur, police_titre
        );

        MLV_draw_text_with_font(
            380 - largeur / 2, 200,
            "GAME OVER",
            police_titre,
            MLV_COLOR_RED
        );

        MLV_draw_text_with_font(
            250, 330,
            "Votre partie est terminee !",
            police_texte,
            MLV_COLOR_WHITE
        );

        MLV_draw_text_with_font(
            250, 400,
            "Cliquez pour revenir au menu",
            police_texte,
            MLV_COLOR_WHITE
        );
    }

    MLV_actualise_window();

    MLV_wait_mouse(NULL, NULL);

    if (police_titre != NULL) {
        MLV_free_font(police_titre);
    }

    if (police_texte != NULL) {
        MLV_free_font(police_texte);
    }
}