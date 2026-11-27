#ifndef SCORE_H
#define SCORE_H
#define NB_SCORE 10

typedef struct{
    char nom_joueur;
    int score_b;
} Score;

Score tab[NB_SCORE];

void score_classement(Score tab[], int n); /*on initialise le classement a 0 pour le debut*/
void score_trier(Score tab[], int n); /*on fait le trie du tableau*/

int score_sauvegarder(Score tab[NB_SCORE], int n); /*on regarde si c'est bien sauvegarder*/

#endif