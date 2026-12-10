
#include <stdio.h>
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
    int x;
    int y;

    int longueur_bouton = 250;
    int largeur_bouton = 80;

    int centre_x = 760 / 2;

    int bouton_x;
    int bouton_y;

    int largeur_texte;
    int hauteur_texte;

    MLV_Font *police;

    int resultat = 0;

    police = MLV_load_font("font/The_Bomb_Sound.ttf", 28);

    if (police == NULL) {
        printf("Erreur lors du chargement de la police\n");
        return 0;
    }

    /* AFFICHAGE DE L'ECRAN */
    MLV_clear_window(MLV_COLOR_BLACK);

    /* TITRE */
    MLV_get_size_of_text_with_font(
        "VICTOIRE !",
        &largeur_texte,
        &hauteur_texte,
        police
    );

    MLV_draw_text_with_font(
        centre_x - largeur_texte / 2,
        150,
        "VICTOIRE !",
        police,
        MLV_COLOR_GOLD
    );

    /* TEXTE */
    MLV_get_size_of_text_with_font(
        "NIVEAU TERMINE",
        &largeur_texte,
        &hauteur_texte,
        police
    );

    MLV_draw_text_with_font(
        centre_x - largeur_texte / 2,
        300,
        "NIVEAU TERMINE",
        police,
        MLV_COLOR_WHITE
    );

    /* BOUTON NIVEAU SUIVANT */
    bouton_x = centre_x - longueur_bouton / 2;
    bouton_y = 450;

    MLV_draw_filled_rectangle(
        bouton_x,
        bouton_y,
        longueur_bouton,
        largeur_bouton,
        MLV_COLOR_FIREBRICK
    );

    MLV_get_size_of_text_with_font(
        "NIVEAU SUIVANT",
        &largeur_texte,
        &hauteur_texte,
        police
    );

    MLV_draw_text_with_font(
        bouton_x + (longueur_bouton - largeur_texte) / 2,
        bouton_y + (largeur_bouton - hauteur_texte) / 2,
        "NIVEAU SUIVANT",
        police,
        MLV_COLOR_WHITE
    );

    /* ACTUALISATION */
    MLV_actualise_window();

    /* RECUPERATION DU CLIC */
    MLV_wait_mouse(&x, &y);

    if (x >= bouton_x &&
        x <= bouton_x + longueur_bouton &&
        y >= bouton_y &&
        y <= bouton_y + largeur_bouton) {

        resultat = 1;
    }

    MLV_free_font(police);

    return resultat;
}
