#include <stdio.h>
#include "../include/score.h"


void score_classement(Score tab[], int n){
    int i;
    for(i=0; i < n; i++){
        tab[i].nom_joueur = '\0';
        tab[i].score_b = 0;
    }
}
/*initialise le classement a 0;*/


void score_trier(Score tab[], int n){
    int i, j;
    Score points;
    for(i=0; i < n; i++){
        points = tab[i];
        j = i;
        while(j > 0 && tab[i].score_b > points.score_b){
            tab[j + 1] = tab[j];
            j --;
        }
        tab[j] = points;
    }
}
/*tri par insertion, on regarde le score si < ou > et on l'echange*/