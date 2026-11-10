#ifndef GRILLE_H
#define GRILLE_H


#define MAX_GRID_WIDTH 40   /* Largeur en cases */
#define MAX_GRID_HEIGHT 30  /* Hauteur en cases */
#define MIN_GRID_WIDTH 10   /* Largeur minimale en cases */
#define MIN_GRID_HEIGHT 10  /* Hauteur minimale en cases */
#define NB_CELLS 1200

#include <stdio.h>


typedef enum {
    CELL_EMPTY,                 /* Case vide */
    CELL_PLAYER,                /* Le/Les Joueurs */
    CELL_BOMB,                  /* Les Bombes (obstacles dynamiques) */
    CELL_EXPLOSION,             /* Les parties de l'explosion (obstacles dynamiques)*/
    CELL_WALL_INDESTRUCTIBLE,   /* Mur incassables */
    CELL_WALL_CRACKED,          /* Mur destructibles */
    CELL_WALL_REINFORCED,       /* Mur renforcé -Explosion-> CELL_WALL_CRACKED*/  
    CELL_WALL_EXPLOSIVE,        /* Mur explosif explose comme une bombe si toucher par explosion*/
    CELL_RUBBLE,                /* Débris de mur, marche comme case vide*/
    CELL_BONUS_MORE_BOMBE,      /* Plus de bombe*/
    CELL_BONUS_MORE_EXPLOSION,  /* L'explosion du joueur va plus loin*/
    CELL_BONUS_INVINCIBLE,      /* Invincibilité tempo*/
    CELL_SPECIAL_DESTRUCTION,   /* Explosion non limité par les murs*/
    CELL_SPECIAL_SQUARE         /* Explosion en carré */
} CellType;

typedef struct {
    int width;
    int height;
    int has_borders;
    CellType cells[MAX_GRID_HEIGHT][MAX_GRID_WIDTH];
} Grid;

/*Fonctions :*/

void clear_grid(Grid *grid);                          /*  - Remplit de CELL_EMPTY */
void init_grid(Grid *grid, int has_borders);          /*  - Initialise tableau */
void update_grid_with_snake(Grid *grid, Snake snake); /* - Marque cellules serpent */
void update_grid_with_food(Grid *grid, Position food);/*  - Marque cellule nourriture */
CellType get_cell(Grid grid, Position p);             /*  - Lecture cellule */
void set_cell(Grid *grid, Position p, CellType type); /*  - Écriture cellule */



#endif