#include <stdio.h>
#include "../include/affiche_score.h"

void afficher_score(Score tab[], int n){
    int i;
    for(i = 0; i < n; i++){
        if(tab[i].nom_joueur[0] != '\0'){
            printf("%d. %s : %d points\n", i+1, tab[i].nom_joueur, tab[i].score_b);
        }
    }
}