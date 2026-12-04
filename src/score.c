#include <stdio.h>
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