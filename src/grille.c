#include <MLV/MLV_all.h>
#include <stdlib.h>
#include "../include/grille.h"


void clear_grid(Grid *grid){
    int ligne, col;
    for (ligne = 0; ligne < MAX_GRID_HEIGHT; ligne++){
        for(col = 0; col < MAX_GRID_WIDTH; col++){
            /* la case est vide */
            grid->cells[ligne][col].terrain = TERRAIN_EMPTY;
            
            /* Aucun bonus sur la case */
            grid->cells[ligne][col].bonus = BONUS_NONE;

            grid->cells[ligne][col].joueur_id = -1;
            grid->cells[ligne][col].bombe.etat = BOMBE_INACTIVE;
            grid->cells[ligne][col].bombe.joueur_id = -1;
            grid->cells[ligne][col].bombe.heure_placement = 0;
            grid->cells[ligne][col].bombe.type = BOMBE_TYPE_NORMALE;
            grid->cells[ligne][col].bombe.niv_explosion.taille_explosion = 0;
            grid->cells[ligne][col].bombe.touche = BOMBE_NON_TOUCHE;
            grid->cells[ligne][col].explosion_timer = 0;
        }
    }
}

void init_grid(Grid *grid, int has_borders){

    int ligne, col;

    grid->width = 19;
    grid->height = 19;

    grid->has_borders = has_borders;

    clear_grid(grid);

    for (ligne = 0; ligne < grid->height; ligne++){

        for (col = 0; col < grid->width; col++){

            /* Murs indestructibles sur les bordures */
            if (has_borders &&
                (ligne == 0 || ligne == grid->height - 1 ||
                 col == 0 || col == grid->width - 1)){

                grid->cells[ligne][col].terrain =
                    TERRAIN_WALL_INDESTRUCTIBLE;
            }

            /* Murs indestructibles une case sur deux */
            else if (ligne % 2 == 0 && col % 2 == 0){

                grid->cells[ligne][col].terrain =
                    TERRAIN_WALL_INDESTRUCTIBLE;
            }

            /* Quelques murs destructibles pour tester */
            else if ((ligne + col) % 3 == 0){

                grid->cells[ligne][col].terrain =
                    TERRAIN_WALL_CRACKED;
            }
        }
    }

    /* Position du joueur */

    /* Zone libre autour du joueur */
    grid->cells[1][1].terrain = TERRAIN_EMPTY;

    /* 2 cases à droite */
    grid->cells[1][2].terrain = TERRAIN_EMPTY;
    grid->cells[1][3].terrain = TERRAIN_EMPTY;

    /* 2 cases en bas */
    grid->cells[2][1].terrain = TERRAIN_EMPTY;
    grid->cells[3][1].terrain = TERRAIN_EMPTY;
}

Cell get_cell(Grid grid, Position p){
    return grid.cells[p.y][p.x];
}

void set_cell(Grid *grid, Position p, BonusType type){
    grid->cells[p.y][p.x].bonus = type;
}


