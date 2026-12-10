#include "../include/niveau.h"
#include "../include/grille.h"
#include <stdlib.h>

/**
 * @file niveau.c
 * @brief Generation aleatoire du terrain et comptage des blocs.
 */

/** @brief Tire un terrain aleatoire selon les proportions definies. */
static TerrainType terrain_aleatoire(void){
    int random = rand() % 100;
    TerrainType ter;

    /* Les probas des murs */
    if(random < 10){
        /* 10% mur explosif */
        ter = TERRAIN_WALL_EXPLOSIVE;
    }
    else if (random < 50){
        /* 40% mur destructible */
        ter = TERRAIN_WALL_CRACKED;
    }
    else if (random < 70){
        /* 20% mur renforce */
        ter = TERRAIN_WALL_REINFORCED;
    }
    else{
        /* 30% case vide */
        ter = TERRAIN_EMPTY;
    }

    return ter;
}

/** @brief Genere les bordures et l'interieur aleatoire du niveau.
 *  @param grid Grille dont les terrains sont modifies.
 */
void generer_niveau_aleatoire(Grid *grid){
    int i, j;
    int random;

    /* Genere les bordures */
    for (i = 0; i < grid->height; i++) {
        grid->cells[i][0].terrain = TERRAIN_WALL_INDESTRUCTIBLE;
        grid->cells[i][grid->width - 1].terrain = TERRAIN_WALL_INDESTRUCTIBLE;
    }

    for (j = 0; j < grid->width; j++) {
        grid->cells[0][j].terrain = TERRAIN_WALL_INDESTRUCTIBLE;
        grid->cells[grid->height - 1][j].terrain =
            TERRAIN_WALL_INDESTRUCTIBLE;
    }

    /* Genere l'interieur du terrain */
    for (i = 1; i < grid->height - 1; i++) {
        for (j = 1; j < grid->width - 1; j++) {

            if ((i == 1 && j <= 3) || (j == 1 && i <= 3)) {
                grid->cells[i][j].terrain = TERRAIN_EMPTY;
            }

            else if (i % 2 == 0 && j % 2 == 0) {
                random = rand() % 100;

                if (random < 80) {
                    grid->cells[i][j].terrain =
                        TERRAIN_WALL_INDESTRUCTIBLE;
                }
                else {
                    grid->cells[i][j].terrain = terrain_aleatoire();
                }
            }

            else {
                grid->cells[i][j].terrain = terrain_aleatoire();
            }
        }
    }
}

/** @brief Compte les murs destructibles, renforces et explosifs.
 *  Objectif : savoir si l'objectif de destruction est termine.
 *  @param grid Grille a parcourir.
 *  @return Nombre de blocs correspondants.
 */
int compte_bloc(Grid *grid){
    int i, j;
    int compter = 0;

    for(i = 0; i < grid->height; i++){
        for(j = 0; j < grid->width; j++){

            if(grid->cells[i][j].terrain == TERRAIN_WALL_CRACKED ||
               grid->cells[i][j].terrain == TERRAIN_WALL_REINFORCED ||
               grid->cells[i][j].terrain == TERRAIN_WALL_EXPLOSIVE){

                compter++;
            }
        }
    }

    return compter;
}
