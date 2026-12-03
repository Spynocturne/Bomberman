#ifndef SCORE_H
#define SCORE_H
#define NB_SCORE 10

typedef struct{
    char nom_joueur[50];
    int score_b;
} Score;

extern Score tab[NB_SCORE];

void init_classement(Score tab[], int n); /*on initialise le classement a 0 pour le debut*/
void score_trier(Score tab[], int n); /*on fait le trie du tableau*/
void afficher_meilleurs_scores(void);

int score_sauvegarder(Score tab[NB_SCORE], int n); /*on regarde si c'est bien sauvegarder*/

#endif