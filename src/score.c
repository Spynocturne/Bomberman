#include <stdio.h>
#include <string.h>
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


int score_charger(Score tab[], int n) {
    FILE *fichier;
    int i;
    int resultat = 0;

    fichier = fopen("scores.txt", "r");

    if (fichier != NULL) {
        init_classement(tab, n);

        for (i = 0; i < n; i++) {
            if (fscanf(fichier, "%49s %d",tab[i].nom_joueur,&tab[i].score_b) == 2) {
                resultat = 1;
            } else {
                i = n;
            }
        }

        fclose(fichier);
        score_trier(tab, n);
    }

    return resultat;
}

int score_sauvegarder(Score tab[], int n) {
    FILE *fichier;
    int i;
    int resultat = 0;

    fichier = fopen("scores.txt", "w");

    if (fichier != NULL) {
        resultat = 1;

        for (i = 0; i < n; i++) {
            if (tab[i].nom_joueur[0] != '\0') {
                if (fprintf(fichier, "%s %d\n",tab[i].nom_joueur,tab[i].score_b) < 0) {
                    resultat = 0;
                }
            }
        }

        if (fclose(fichier) != 0) {
            resultat = 0;
        }
    }

    return resultat;
}

int ajouter_score(Score tab[], int n, char nom[], int score) {
    int i, j;
    int resultat = 0;

    i = 0;

    while (i < n && resultat == 0) {
        if (tab[i].nom_joueur[0] == '\0' ||
            score > tab[i].score_b) {

            for (j = n - 1; j > i; j--) {
                tab[j] = tab[j - 1];
            }

            strncpy(tab[i].nom_joueur, nom, 49);
            tab[i].nom_joueur[49] = '\0';
            tab[i].score_b = score;

            resultat = 1;
        }

        i++;
    }

    return resultat;
}