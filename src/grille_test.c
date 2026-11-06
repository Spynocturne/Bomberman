#include "grille.c"

#define MAX 3
void affichage_matrice(int mat[MAX][MAX], int lar, int lon){
    int i, j;
    for(i = 0; i<lar; i++)
        for(j = 0; i<lon; j++)
            printf(" [%d] ", mat[i][j]);
}

void init_mat(int mat[MAX][MAX], int lar, int lon){
    int i, j;
    for(i = 0; i<lar; i++)
        for(j = 0; i<lon; j++)
            mat[i][j] = 0;
}

void init_joueur(int mat[MAX][MAX]){
    mat[1][1] = 1;
}

void place_joueur(int mat[MAX][MAX], int x, int y){
    mat[x][y] = 1;
}