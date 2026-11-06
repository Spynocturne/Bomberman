#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void affichage_matrice(int mat[MAX][MAX], int lar, int lon){
    int i, j;
    for(i = 0; i < lar; i++) {
        for(j = 0; j < lon; j++) { 
            printf(" [%d] ", mat[i][j]);
        }
        printf("\n");
    }
}

void init_mat(int mat[MAX][MAX], int lar, int lon){
    int i, j;
    for(i = 0; i < lar; i++) {
        for(j = 0; j < lon; j++) {
            mat[i][j] = 0;
        }
    }
}

void init_joueur(int mat[MAX][MAX]){
    mat[1][1] = 1;
}

void place_joueur(int mat[MAX][MAX], int x, int y){
    mat[x][y] = 1;
}

int main(){
    int mat[MAX][MAX];
    int lar = 10, lon = 5;

    init_mat(mat, lar, lon);
    place_joueur(mat, 1, 1);
    affichage_matrice(mat, lar, lon);

    exit(EXIT_SUCCESS);
}
