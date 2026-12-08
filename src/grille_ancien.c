#include "grille.h"

/**
 * @file grille_ancien.c
 * @brief Ancienne implementation de la gestion des grilles.
 *
 * Ce fichier correspond a une version anterieure et n'est pas compilee par
 * le Makefile principal.
 */

/*Fonctions :*/
/*
void clear_grid(Grid *grid)                            - Remplit de CELL_EMPTY
void init_grid(Grid *grid, int has_borders)            - Initialise tableau
void update_grid_with_snake(Grid *grid, Snake snake)   - Marque cellules serpent
void update_grid_with_food(Grid *grid, Position food)  - Marque cellule nourriture
CellType get_cell(Grid grid, Position p)               - Lecture cellule
void set_cell(Grid *grid, Position p, CellType type)   - Écriture cellule
*/


/** @brief Vide les cases de la grille selon ses dimensions courantes.
 *  @param grid Grille a vider.
 */
void clear_grid(Grid *grid) {
    int i, j;
    for (j=0; j<grid->height; j++) {
        for (i=0; i<grid->width; i++) {
            grid->cells[j][i].terrain = TERRAIN_EMPTY;  /* cells[y][x] */
        }
    }
}

/** @brief Construit une ancienne grille de dimensions donnees.
 *  @param width Largeur de la grille.
 *  @param height Hauteur de la grille.
 *  @param has_borders Indique si la grille comporte des bordures.
 *  @return Grille initialisee.
 */
Grid init_grid(int width, int height, int has_borders) {
    /* initialisation de la grille */
    Grid grid;

    grid.width = width;
    grid.height = height;

    /* remplie la grille de cellule vide */ 
    clear_grid(&grid);

    /* défini si la grille à des murs */
    grid.has_borders = has_borders;

    return grid;
}

/** @brief Lit une cellule a l'aide d'un pointeur de position.
 *  @param grid Grille consultee.
 *  @param p Coordonnees de la cellule.
 *  @return Cellule lue.
 */
Cell get_cell(Grid *grid, Position *p) {
    return grid->cells[p->y][p->x];  /* cells[y][x] */
}

/** @brief Ancienne operation d'ecriture d'une cellule.
 *  @param grid Grille cible.
 *  @param p Coordonnees de la cellule.
 *  @param type Valeur de type CellType a affecter.
 *  @warning Cette interface historique n'est pas compatible avec l'API actuelle.
 */
void set_cell(Grid *grid, Position *p, CellType type){
    grid->cells[p->y][p->x] = type;  /* cells[y][x] */
}