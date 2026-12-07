#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/fin_partie.h"

void afficher_victoire(int niveau)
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
            "VICTOIRE !", &largeur, &hauteur, police_titre
        );

        MLV_draw_text_with_font(
            380 - largeur / 2, 200,
            "VICTOIRE !",
            police_titre,
            MLV_COLOR_GOLD
        );

        MLV_get_size_of_text_with_font(
            "Niveau termine !", &largeur, &hauteur, police_texte
        );

        MLV_draw_text_with_font(
            380 - largeur / 2, 330,
            "Niveau termine !",
            police_texte,
            MLV_COLOR_WHITE
        );

        {
            char texte[50];

            sprintf(texte, "Niveau : %d", niveau);

            MLV_get_size_of_text_with_font(
                texte, &largeur, &hauteur, police_texte
            );

            MLV_draw_text_with_font(
                380 - largeur / 2, 400,
                texte,
                police_texte,
                MLV_COLOR_GREEN
            );
        }

        MLV_get_size_of_text_with_font(
            "Cliquez pour continuer", &largeur, &hauteur, police_texte
        );

        MLV_draw_text_with_font(
            380 - largeur / 2, 550,
            "Cliquez pour continuer",
            police_texte,
            MLV_COLOR_WHITE
        );
    }

    MLV_actualise_window();
    MLV_wait_mouse(NULL, NULL);

    if (police_titre != NULL)
        MLV_free_font(police_titre);

    if (police_texte != NULL)
        MLV_free_font(police_texte);
}


void afficher_defaite(int score)
{
    MLV_Font *police_titre;
    MLV_Font *police_texte;
    int largeur;
    int hauteur;
    char texte[50];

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

        sprintf(texte, "Score final : %d", score);

        MLV_get_size_of_text_with_font(
            texte, &largeur, &hauteur, police_texte
        );

        MLV_draw_text_with_font(
            380 - largeur / 2, 330,
            texte,
            police_texte,
            MLV_COLOR_WHITE
        );

        MLV_get_size_of_text_with_font(
            "Cliquez pour revenir au menu", &largeur, &hauteur,
            police_texte
        );

        MLV_draw_text_with_font(
            380 - largeur / 2, 500,
            "Cliquez pour revenir au menu",
            police_texte,
            MLV_COLOR_WHITE
        );
    }

    MLV_actualise_window();
    MLV_wait_mouse(NULL, NULL);

    if (police_titre != NULL)
        MLV_free_font(police_titre);

    if (police_texte != NULL)
        MLV_free_font(police_texte);
}