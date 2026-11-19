#ifndef SCORE_H
#define SCORE_H
#define NB_SCORE 1000

typedef struct{
    char nom_joueur;
    int score_b;
} Score;

Score tab[NB_SCORE];

int score_save(Score tab[NB_SCORE], int n);
int score_classement(Score tab[NB_SCORE], int n, int score);

#endif