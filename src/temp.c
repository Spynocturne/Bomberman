#include <stdio.h>
#include <time.h>
#include <MLV/MLV_all.h>
#include "../include/temp.h"

/**
 * @file temp.c
 * @brief Utilitaires d'affichage du temps ecoule.
 */

/** @brief Affiche periodiquement le temps ecoule depuis le premier appel. */
void display_time()
{
    static clock_t start_time = 0;
    static clock_t last_time = 0;
    clock_t current_time;

    if (start_time == 0)
        start_time = clock();

    current_time = clock();

    if (current_time - last_time >= CLOCKS_PER_SEC / 2)
    {
        printf("Temps : %.2f secondes\n",
            (double)(current_time - start_time) / CLOCKS_PER_SEC);
        last_time = current_time;
    }
}


/** @brief Dessine le temps en secondes dans l'interface de jeu.
 *  @param temps Temps affiche, en secondes.
 */
void afficher_timer(int temps)
{
    char texte[20];
    int i;
    int nombre;
    int chiffre;
    int debut;
    int fin;
    char temporaire;

    i = 0;
    nombre = temps;

    if (nombre == 0) {
        texte[i] = '0';
        i++;
    }

    while (nombre > 0) {
        chiffre = nombre % 10;
        texte[i] = '0' + chiffre;
        i++;
        nombre = nombre / 10;
    }

    texte[i] = '\0';

    debut = 0;
    fin = i - 1;

    while (debut < fin) {
        temporaire = texte[debut];
        texte[debut] = texte[fin];
        texte[fin] = temporaire;

        debut++;
        fin--;
    }

    MLV_draw_text(590, 15, "TEMPS :",
              MLV_COLOR_ORANGE_RED);

    if (temps >= 0) {
        MLV_draw_text(680, 15, texte, MLV_COLOR_WHITE);
    } else {
        MLV_draw_text(680, 15, texte, MLV_COLOR_ORANGE_RED);
    }
}