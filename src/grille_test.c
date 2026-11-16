#include <MLV/MLV_all.h>
#include <stdlib.h>
#include "grille.h"


void clear_grid(Grid *grid){
    int ligne, col;
    for (ligne = 0; ligne < MAX_GRID_HEIGHT; ligne++){
        for(col = 0; col < MAX_GRID_WIDTH; col++){
            /* la case est vide */
            grille->cells[ligne][col].terrain = TERRAIN_EMPTY;
            
            /* Aucun bonus sur la case */
            grille->cells[ligne][colonne].bonus = BONUS_NONE;

            /* Aucun joueur sur la case */
            grille->cells[ligne][colonne].joueur_id = -1;

            /* Aucune explosion sur la case */
            grille->cells[ligne][colonne].explosion_timer = 0;
        }
    }
}
void init_grid(Grid *grid, int has_borders){
    int ligne, col;

    grille->width = 20;
    grille->height = 20;

    grille->has_borders = has_borders;

    clear_grid(grille);

    for (ligne = 0; ligne < grille->height; ligne++){
        for (col = 0; col < grille->width; col++){
            /* on met des murs indestructibles sur les bordures */
            if (has_borders && (ligne == 0 || ligne == grille->height - 1
                 || col == 0 || col == grille->width - 1)){
                grille->cells[ligne][col].terrain = TERRAIN_WALL_INDESTRUCTIBLE;
            }
        }
    }
    /* mur destructible */

    grille->cells[1][3].terrain = TERRAIN_WALL_CRACKED;

    /* position joueur */
    grille->cells[1][1].terrain = TERRAIN_EMPTY;
    
}

Cell get_cell(Grid grille, Position position){
    return grille.cells[position.y][position.x];
}

void set_cell(Grid *grid, Position p, CellType type){
    grille->cells[position.y][position.x] = nouvelle_case;
}

                
                
    















int main() {
    MLV_Event event;
    int sortir = 0;

    MLV_create_window("Bomberman", "Test du Jeu", 800, 800);

    MLV_clear_window(MLV_COLOR_FIREBRICK);
    MLV_draw_filled_rectangle(400, 400, 50, 50, MLV_COLOR_RED);
    MLV_actualise_window();

    while (sortir != 1) {
        event = MLV_wait_event(
            NULL, NULL, NULL,
            NULL, NULL, NULL,
            NULL, NULL, NULL
        );

        if (event == MLV_NONE) {
            sortir = 1;
        }
    }

    MLV_free_window();

    exit(EXIT_SUCCESS);
}
