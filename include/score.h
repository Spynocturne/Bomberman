#ifndef SCORE_H
#define SCORE_H
#define NB_SCORE 10

typedef struct{
    char nom_joueur[50];
    int score_b;
} Score;

void init_classement(Score tab[], int n); /*on initialise le classement a 0 pour le debut*/
void score_trier(Score tab[], int n); /*on fait le trie du tableau*/

int score_sauvegarder(Score tab[NB_SCORE], int n); /*on regarde si c'est bien sauvegarder*/
int score_charger(Score tab[], int n);

int ajouter_score(Score tab[], int n, char nom[], int score);

#endif