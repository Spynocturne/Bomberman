#include <MLV/MLV_all.h>
#include <stdlib.h>
#include "grille.h"


void clear_grid(Grid *grid){
    int ligne, col;
    for (ligne = 0; ligne < MAX_GRID_HEIGHT; ligne++){
        for(col = 0; col < MAX_GRID_WIDTH; col++){
            /* la case est vide */
            grid->cells[ligne][col].terrain = TERRAIN_EMPTY;
            
            /* Aucun bonus sur la case */
            grid->cells[ligne][colonne].bonus = BONUS_NONE;

            /* Aucun joueur sur la case */
            grid->cells[ligne][colonne].joueur_id = -1;

            /* Aucune explosion sur la case */
            grid->cells[ligne][colonne].explosion_timer = 0;
        }
    }
}
void init_grid(Grid *grid, int has_borders){
    int ligne, col;

    grid->width = 20;
    grid->height = 20;

    grid->has_borders = has_borders;

    clear_grid(grid);

    for (ligne = 0; ligne < grid->height; ligne++){
        for (col = 0; col < grid->width; col++){
            /* on met des murs indestructibles sur les bordures */
            if (has_borders && (ligne == 0 || ligne == grid->height - 1
                 || col == 0 || col == grid->width - 1)){
                grid->cells[ligne][col].terrain = TERRAIN_WALL_INDESTRUCTIBLE;
            }
        }
    }
    /* mur destructible */

    grid->cells[1][3].terrain = TERRAIN_WALL_CRACKED;

    /* position joueur */
    grid->cells[1][1].terrain = TERRAIN_EMPTY;
    
}

Cell get_cell(Grid grid, Position p){
    return grid.cells[p.y][p.x];
}

void set_cell(Grid *grid, Position p, BonusType type){
    grid->cells[p.y][p.x] = nouvelle_case;
}


