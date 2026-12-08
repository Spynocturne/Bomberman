#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/affiche_score.h"

/**
 * @file affiche_score.c
 * @brief Rendu graphique du classement des meilleurs scores.
 */

/**
 * @brief Convertit un entier en texte et le dessine aux coordonnees indiquees.
 * @param nombre Valeur a afficher.
 * @param x Abscisse d'affichage.
 * @param y Ordonnee d'affichage.
 */
static void afficher_nombre(int nombre, int x, int y)
{
    char texte[20];
    int i;
    int chiffre;
    int debut;
    int fin;
    char temporaire;

    i = 0;

    if (nombre == 0) {
        texte[i] = '0';
        i++;
    }

    while (nombre > 0) {
        chiffre = nombre % 10;
        texte[i] = '0' + chiffre;
        nombre = nombre / 10;
        i++;
    }

    texte[i] = '\0';

    /* Remettre les chiffres dans le bon ordre */
    debut = 0;
    fin = i - 1;

    while (debut < fin) {
        temporaire = texte[debut];
        texte[debut] = texte[fin];
        texte[fin] = temporaire;

        debut++;
        fin--;
    }

    MLV_draw_text(x, y, texte, MLV_COLOR_WHITE);
}


/**
 * @brief Dessine le classement, ses colonnes et chacune de ses entrees.
 * @param tab Tableau de scores a afficher.
 * @param n Nombre d'entrees a dessiner.
 */
void afficher_score(Score tab[], int n)
{
    int i;
    int y = 160;

    MLV_clear_window(MLV_COLOR_BLACK);

    MLV_draw_text(200, 60,
                  "CLASSEMENT DES 10 MEILLEURS SCORES",
                  MLV_COLOR_GOLD);

    /* Titres des colonnes */
    MLV_draw_text(150, 120, "RANG", MLV_COLOR_GOLD);
    MLV_draw_text(300, 120, "JOUEUR", MLV_COLOR_GOLD);
    MLV_draw_text(500, 120, "SCORE", MLV_COLOR_GOLD);

    /* Affichage des 10 places */
    for (i = 0; i < n; i++) {

        /* Numero du classement */
        switch (i + 1) {
            case 1:
                MLV_draw_text(160, y, "1", MLV_COLOR_WHITE);
                break;
            case 2:
                MLV_draw_text(160, y, "2", MLV_COLOR_WHITE);
                break;
            case 3:
                MLV_draw_text(160, y, "3", MLV_COLOR_WHITE);
                break;
            case 4:
                MLV_draw_text(160, y, "4", MLV_COLOR_WHITE);
                break;
            case 5:
                MLV_draw_text(160, y, "5", MLV_COLOR_WHITE);
                break;
            case 6:
                MLV_draw_text(160, y, "6", MLV_COLOR_WHITE);
                break;
            case 7:
                MLV_draw_text(160, y, "7", MLV_COLOR_WHITE);
                break;
            case 8:
                MLV_draw_text(160, y, "8", MLV_COLOR_WHITE);
                break;
            case 9:
                MLV_draw_text(160, y, "9", MLV_COLOR_WHITE);
                break;
            case 10:
                MLV_draw_text(160, y, "10", MLV_COLOR_WHITE);
                break;
        }

        if (tab[i].nom_joueur[0] != '\0') {

            /* Nom du joueur */
            MLV_draw_text(300, y, tab[i].nom_joueur,
                          MLV_COLOR_WHITE);

            /* Score du joueur */
            afficher_nombre(tab[i].score_b, 500, y);

        } else {

            MLV_draw_text(300, y, "---", MLV_COLOR_WHITE);
            MLV_draw_text(500, y, "---", MLV_COLOR_WHITE);
        }

        y += 45;
    }

    MLV_draw_text(230, 650, "Cliquez pour revenir",
                  MLV_COLOR_GREY);
}
