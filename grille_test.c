
#include <stdio.h>
#include <stdlib.h>

/**
 * @file grille_test.c
 * @brief Test autonome d'initialisation et d'affichage d'une matrice.
 */

#define MAX 3
/** @brief Affiche une matrice de dimensions donnees.
 *  @param mat Matrice a afficher.
 *  @param lar Nombre de lignes.
 *  @param lon Nombre de colonnes.
 */
void affichage_matrice(int mat[MAX][MAX], int lar, int lon){
    int i, j;
    for(i = 0; i < lar; i++) {
        for(j = 0; j < lon; j++) { 
            printf(" [%d] ", mat[i][j]);
        }
        printf("\n"); 
    }
}
/** @brief Initialise les cases de la matrice a zero.
 *  @param mat Matrice a initialiser.
 *  @param lar Nombre de lignes.
 *  @param lon Nombre de colonnes.
 */
void init_mat(int mat[MAX][MAX], int lar, int lon){
    int i, j;
    for(i = 0; i < lar; i++) {
        for(j = 0; j < lon; j++) { 
            mat[i][j] = 0;
        }
    }
}
/** @brief Place le marqueur du joueur au centre de la matrice.
 *  @param mat Matrice modifiee.
 */
void init_joueur(int mat[MAX][MAX]){
    mat[1][1] = 1;
}
/** @brief Place le marqueur du joueur a une position donnee.
 *  @param mat Matrice modifiee.
 *  @param x Indice de ligne.
 *  @param y Indice de colonne.
 */
void place_joueur(int mat[MAX][MAX], int x, int y){
    mat[x][y] = 1;
}
/** @brief Initialise puis affiche la matrice de test.
 *  @return EXIT_SUCCESS si le programme se termine normalement.
 */
int main(){
    int mat[MAX][MAX];
    int lar = 3, lon = 3;
    init_mat(mat, lar, lon);
    place_joueur(mat, 1, 1);
    affichage_matrice(mat, lar, lon);
    exit(EXIT_SUCCESS);
}
