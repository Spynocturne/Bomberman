#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/menu_charger_partie.h"
#include "../include/sauvegarde.h"

/**
 * @file menu_charger_partie.c
 * @brief Selection et chargement d'un emplacement de sauvegarde.
 */

/**
 * @brief Affiche les emplacements et charge celui selectionne.
 * @param grille Grille recevant la sauvegarde chargee.
 * @param joueur Joueur recevant les donnees restaurees.
 * @return Emplacement charge, ou 0 si l'action est annulee ou echoue.
 */
int afficher_menu_charger_partie(Grid *grille, Joueur *joueur)
{
    /* Coordonnees de la souris */
    int x;
    int y;

    /* Dimensions des boutons */
    int longueur_bouton = 250;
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
  
    MLV_Font *police = MLV_load_font("font/The_Bomb_Sound.ttf", 28);
    
    /* Resultat */
    int resultat = 0;
    int emplacement;

    if (police == NULL) {
        printf("Erreur lors du chargement de la police\n");
        resultat = 0;
    }

    if (police != NULL) {

        /* Affichage du menu */
        MLV_clear_window(MLV_COLOR_BLACK);

        /* Titre du menu */
        MLV_get_size_of_text_with_font("CHARGER PARTIE",
                                       &largeur_texte,
                                       &hauteur_texte,
                                       police);

        MLV_draw_text_with_font(centre_x - largeur_texte / 2,
                                80,
                                "CHARGER PARTIE",
                                police,
                                MLV_COLOR_GOLD);

        bouton_x = centre_x - longueur_bouton / 2;

        /* BOUTON SAUVEGARDE 1 */
        bouton_y = 180;

        MLV_draw_filled_rectangle(bouton_x, bouton_y,
                                  longueur_bouton, largeur_bouton,
                                  MLV_COLOR_FIREBRICK);

        MLV_get_size_of_text_with_font("Sauvegarde 1",
                                       &largeur_texte,
                                       &hauteur_texte,
                                       police);

        MLV_draw_text_with_font(
            bouton_x + (longueur_bouton - largeur_texte) / 2,
            bouton_y + (largeur_bouton - hauteur_texte) / 2,
            "Sauvegarde 1",
            police,
            MLV_COLOR_WHITE);

        /* BOUTON SAUVEGARDE 2 */
        bouton_y = 280;

        MLV_draw_filled_rectangle(bouton_x, bouton_y,
                                  longueur_bouton, largeur_bouton,
                                  MLV_COLOR_FIREBRICK);

        MLV_get_size_of_text_with_font("Sauvegarde 2",
                                       &largeur_texte,
                                       &hauteur_texte,
                                       police);

        MLV_draw_text_with_font(
            bouton_x + (longueur_bouton - largeur_texte) / 2,
            bouton_y + (largeur_bouton - hauteur_texte) / 2,
            "Sauvegarde 2",
            police,
            MLV_COLOR_WHITE);

        /* BOUTON SAUVEGARDE 3 */
        bouton_y = 380;

        MLV_draw_filled_rectangle(bouton_x, bouton_y,
                                  longueur_bouton, largeur_bouton,
                                  MLV_COLOR_FIREBRICK);

        MLV_get_size_of_text_with_font("Sauvegarde 3",
                                       &largeur_texte,
                                       &hauteur_texte,
                                       police);

        MLV_draw_text_with_font(
            bouton_x + (longueur_bouton - largeur_texte) / 2,
            bouton_y + (largeur_bouton - hauteur_texte) / 2,
            "Sauvegarde 3",
            police,
            MLV_COLOR_WHITE);

        /* BOUTON SAUVEGARDE 4 */
        bouton_y = 480;

        MLV_draw_filled_rectangle(bouton_x, bouton_y,
                                  longueur_bouton, largeur_bouton,
                                  MLV_COLOR_FIREBRICK);

        MLV_get_size_of_text_with_font("Sauvegarde 4",
                                       &largeur_texte,
                                       &hauteur_texte,
                                       police);

        MLV_draw_text_with_font(
            bouton_x + (longueur_bouton - largeur_texte) / 2,
            bouton_y + (largeur_bouton - hauteur_texte) / 2,
            "Sauvegarde 4",
            police,
            MLV_COLOR_WHITE);

        /* BOUTON RETOUR */
        bouton_y = 590;

        MLV_draw_filled_rectangle(bouton_x, bouton_y,
                                  longueur_bouton, largeur_bouton,
                                  MLV_COLOR_GRAY);

        MLV_get_size_of_text_with_font("Retour",
                                       &largeur_texte,
                                       &hauteur_texte,
                                       police);

        MLV_draw_text_with_font(
            bouton_x + (longueur_bouton - largeur_texte) / 2,
            bouton_y + (largeur_bouton - hauteur_texte) / 2,
            "Retour",
            police,
            MLV_COLOR_WHITE);

        /* Actualisation de la fenetre */
        MLV_actualise_window();

        /* Recuperation du clic de la souris */
        MLV_wait_mouse(&x, &y);

        /* Verification du bouton selectionne */
        bouton_y = 180;
        emplacement = 0;

        if (x >= bouton_x && x <= bouton_x + longueur_bouton &&
            y >= bouton_y && y <= bouton_y + largeur_bouton) {

            emplacement = 1;
        }

        bouton_y = 280;

        if (x >= bouton_x && x <= bouton_x + longueur_bouton &&
            y >= bouton_y && y <= bouton_y + largeur_bouton) {

            emplacement = 2;
        }

        bouton_y = 380;

        if (x >= bouton_x && x <= bouton_x + longueur_bouton &&
            y >= bouton_y && y <= bouton_y + largeur_bouton) {

            emplacement = 3;
        }

        bouton_y = 480;

        if (x >= bouton_x && x <= bouton_x + longueur_bouton &&
            y >= bouton_y && y <= bouton_y + largeur_bouton) {

            emplacement = 4;
        }

        /* BOUTON RETOUR */
        bouton_y = 590;

        if (x >= bouton_x && x <= bouton_x + longueur_bouton &&
            y >= bouton_y && y <= bouton_y + largeur_bouton) {

            emplacement = 0;
        }

        /* Chargement de la sauvegarde */
        if (emplacement != 0) {

            if (charger_partie(grille, joueur, emplacement) == 1) {
                resultat = emplacement;
            }
            else {
                MLV_clear_window(MLV_COLOR_BLACK);

                MLV_draw_text_with_font(
                    180, 300,
                    "Sauvegarde invalide ou inexistante",
                    police,
                    MLV_COLOR_RED);

                MLV_actualise_window();

                MLV_wait_seconds(2);
            }
        }

        /* Liberation de la police */
        MLV_free_font(police);
    }

    return resultat;
}
