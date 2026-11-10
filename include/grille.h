#ifndef GRILLE_H
#define GRILLE_H


#define MAX_GRID_WIDTH 40   /* Largeur en cases */
#define MAX_GRID_HEIGHT 30  /* Hauteur en cases */
#define MIN_GRID_WIDTH 10   /* Largeur minimale en cases */
#define MIN_GRID_HEIGHT 10  /* Hauteur minimale en cases */
#define NB_CELLS 1200

#include <stdio.h>


/*les different type de terrain possible pour les cases*/
typedef enum {
    TERRAIN_EMPTY,                 /* Case vide */
    TERRAIN_WALL_INDESTRUCTIBLE,   /* Mur incassable */
    TERRAIN_WALL_CRACKED,          /* Mur destructible */
    TERRAIN_WALL_REINFORCED,       /* Mur renforcé - Explosion -> TERRAIN_WALL_CRACKED */
    TERRAIN_WALL_EXPLOSIVE,        /* Mur explosif - Explose comme une bombe si touché par une explosion */
    TERRAIN_RUBBLE                 /* Débris de mur, marche comme une case vide */
} TerrainType;


/*Les differents Bonus*/
typedef enum {
    BONUS_NONE,                 /* Aucun bonus */
    BONUS_MORE_BOMBS,           /* Augmente le nombre de bombes que le joueur peut poser */
    BONUS_MORE_EXPLOSION,       /* Augmente la portée des explosions du joueur */
    BONUS_INVINCIBLE,           /* Invincibilité temporaire */
    BONUS_SPECIAL_DESTRUCTION,  /* Explosion non limitée par les murs */
    BONUS_SPECIAL_SQUARE        /* Explosion en carré */
} BonusType;


typedef struct {
    TerrainType terrain;        /* Type de terrain de la case */
    BonusType bonus;            /* Bonus présent sur la case */

    int joueur_id;              /* Identifiant du joueur présent sur la case, -1 si aucun */
    int bombe_id;               /* Identifiant de la bombe présente sur la case, -1 si aucune */
    int explosion_timer;        /* Temps restant avant disparition de l'explosion */
} Cell;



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