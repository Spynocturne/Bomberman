#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/affiche_score.h"

void afficher_score(Score tab[], int n) {
    int i;
    int y = 150;
    char texte[100];

    MLV_draw_text(250, 80, "MEILLEURS SCORES",
                  MLV_COLOR_WHITE);

    for (i = 0; i < n; i++) {
        if (tab[i].nom_joueur[0] != '\0') {

            sprintf(texte, "%d. %s : %d points",
                    i + 1,
                    tab[i].nom_joueur,
                    tab[i].score_b);

            MLV_draw_text(200, y, texte, MLV_COLOR_WHITE);

            y += 40;
        }
    }
}