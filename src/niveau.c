#include "niveau.h"
#include "../include/grille.h"
#include <stdlib.h>

/**
 * @file niveau.c
 * @brief Generation aleatoire du terrain et comptage des blocs.
 */

/** @brief Remplit une partie de la grille avec des terrains aleatoires.
 *  @param grid Grille dont les terrains sont modifies.
 */
void generer_platform_aleatoire(Grid*grid){
    int i, j;
    int random;
    for (i = 0; i < grid->height; i++) {
        for (j = 0; j < grid->width; j++) {
            grid->cells[1][1].terrain = TERRAIN_EMPTY;

             /* 2 cases à droite */
            grid->cells[1][2].terrain = TERRAIN_EMPTY;
            grid->cells[1][3].terrain = TERRAIN_EMPTY;

             /* 2 cases en bas */
            grid->cells[2][1].terrain = TERRAIN_EMPTY;
            grid->cells[3][1].terrain = TERRAIN_EMPTY;
            if (i > 3 && j > 3) {
                random = rand() % 100; /*la prob du terrain*/
                if (random < 30){
                    grid->cells[i][j].terrain = TERRAIN_WALL_INDESTRUCTIBLE;
                }
                else if(random < 50){
                    grid->cells[i][j].terrain = TERRAIN_WALL_CRACKED;
                }
                else if (random < 60){
                    grid->cells[i][j].terrain = TERRAIN_WALL_REINFORCED;
                }
                else if (random < 70){
                    grid->cells[i][j].terrain = TERRAIN_WALL_EXPLOSIVE;
                }
                else{
                    grid->cells[i][j].terrain = TERRAIN_EMPTY;
                }
            }
        }
    }
}
/*a voir comment les probabilités sont réparties bien/mal*/

/** @brief Compte les murs destructibles, renforces et explosifs. Objetif, savoir si l'objetif de destruction est terminé.
 *  @param grid Grille a parcourir.
 *  @return Nombre de blocs correspondants.
 */
int compte_bloc(Grid*grid){
    int i, j;
    int compter = 0;
    for(i=0; i < grid->height; i++){
        for(j=0; j < grid->width; j++){
            if(grid->cells[i][j].terrain==TERRAIN_WALL_CRACKED || grid->cells[i][j].terrain == TERRAIN_WALL_REINFORCED || grid->cells[i][j].terrain == TERRAIN_WALL_EXPLOSIVE){
                compter++;
            }
        }
    }
    return compter;
}