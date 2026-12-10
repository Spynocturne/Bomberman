#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/menu_sauvegarder_partie.h"

/**
 * @file menu_sauvegarder_partie.c
 * @brief Affichage et selection d'un emplacement de sauvegarde.
 */

/**
 * @brief Affiche quatre emplacements et attend la selection du joueur.
 * @return Numero de l'emplacement selectionne, ou 0 si aucun bouton ne correspond.
 */
int afficher_menu_sauvegarder_partie(void)
{
    int x;
    int y;

    int longueur_bouton = 250;
    int largeur_bouton = 70;

    int centre_x = 760 / 2;

    int bouton_x;
    int bouton_y;

    int largeur_texte;
    int hauteur_texte;

    int emplacement = 0;
    int i;

    char texte[30];

    MLV_Font *police;

    police = MLV_load_font("font/The_Bomb_Sound.ttf", 28);

    if (police != NULL) {

        MLV_clear_window(MLV_COLOR_BLACK);

        /* TITRE */
        MLV_get_size_of_text_with_font(
            "SAUVEGARDER",
            &largeur_texte,
            &hauteur_texte,
            police
        );

        MLV_draw_text_with_font(
            centre_x - largeur_texte / 2,
            80,
            "SAUVEGARDER",
            police,
            MLV_COLOR_GOLD
        );

        bouton_x = centre_x - longueur_bouton / 2;

        /* AFFICHAGE DES 4 EMPLACEMENTS */
        for (i = 1; i <= 4; i++) {

            bouton_y = 180 + (i - 1) * 100;

            MLV_draw_filled_rectangle(
                bouton_x,
                bouton_y,
                longueur_bouton,
                largeur_bouton,
                MLV_COLOR_FIREBRICK
            );

            sprintf(texte, "Emplacement %d", i);

            MLV_get_size_of_text_with_font(
                texte,
                &largeur_texte,
                &hauteur_texte,
                police
            );

            MLV_draw_text_with_font(
                bouton_x + (longueur_bouton - largeur_texte) / 2,
                bouton_y + (largeur_bouton - hauteur_texte) / 2,
                texte,
                police,
                MLV_COLOR_WHITE
            );
        }

        /* ACTUALISATION */
        MLV_actualise_window();

        /* RECUPERATION DU CLIC */
        MLV_wait_mouse(&x, &y);

        /* VERIFICATION DE L'EMPLACEMENT CHOISI */
        for (i = 1; i <= 4; i++) {

            bouton_y = 180 + (i - 1) * 100;

            if (x >= bouton_x &&
                x <= bouton_x + longueur_bouton &&
                y >= bouton_y &&
                y <= bouton_y + largeur_bouton) {

                emplacement = i;
            }
        }

        MLV_free_font(police);
    }

    return emplacement;
}
