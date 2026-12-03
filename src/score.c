#include <stdio.h>
#include "../include/controls.h"
#include "../include/grille.h"
#include "../include/score.h"

Score tab[NB_SCORE];


void init_classement(Score tab[], int n){
    int i;
    for(i=0; i < n; i++){
        tab[i].nom_joueur[0] = '\0'; /*parcours le tableau des noms et le initialise a vide*/
        tab[i].score_b = 0; /*initialise le score a 0 sur l'ensemble du tableau*/
    }
}
/*initialise le classement a 0;*/


int score_bonus(int score, BonusType bonus){
    if(bonus != BONUS_NONE){
        score += 100;
    }
    return score;
}


void score_trier(Score tab[], int n){
    int i, j;
    Score points;

    for(i = 1; i < n; i++){
        points = tab[i];
        j = i;

        while(j > 0 && tab[j - 1].score_b < points.score_b){
            tab[j] = tab[j - 1];
            j--;
        }

        tab[j] = points;
    }
}
/*tri par insertion, on regarde le score si < ou > et on l'echange*/

void afficher_meilleurs_scores(void){
    int continuer = 1;
    int nombre_scores = 0;
    int i;
    ToucheClavier touche;

    score_trier(tab, NB_SCORE);

    for (i = 0; i < NB_SCORE; i++) {
        if (tab[i].nom_joueur[0] != '\0' || tab[i].score_b > 0)
            nombre_scores++;
    }

    while (continuer) {
        MLV_clear_window(MLV_COLOR_BLACK);
        MLV_draw_text(275, 100, "MEILLEURS SCORES");

        if (nombre_scores == 0) {
            MLV_draw_text(240, 300, "Aucun score enregistre pour le moment.");
        } else {
            int rang = 0;

            for (i = 0; i < NB_SCORE; i++) {
                if (tab[i].nom_joueur[0] != '\0' || tab[i].score_b > 0) {
                    rang++;
                    MLV_draw_text(
                        220,
                        190 + rang * 35,
                        "%d. %s - %d points",
                        rang,
                        tab[i].nom_joueur[0] == '\0'
                            ? "Joueur"
                            : tab[i].nom_joueur,
                        tab[i].score_b
                    );
                }
            }
        }

        MLV_draw_text(220, 650, "Echap ou clic pour revenir au menu");
        MLV_actualise_window();

        touche = get_event();
        if (touche == ESCAPE || touche == MOUSE_LEFT_CLICK)
            continuer = 0;

        MLV_wait_milliseconds(16);
    }
}