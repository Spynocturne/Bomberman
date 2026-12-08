#ifndef GRILLE_H
#define GRILLE_H

/**
 * @file grille.h
 * @brief Types et operations de base sur la grille de jeu.
 */

#include <stdio.h>
#include "bombe.h"
#include "position.h"

#define MAX_GRID_WIDTH 50   /**< Largeur maximale de la grille, en cases. */
#define MAX_GRID_HEIGHT 30  /**< Hauteur maximale de la grille, en cases. */
#define MIN_GRID_WIDTH 10   /**< Largeur minimale de la grille, en cases. */
#define MIN_GRID_HEIGHT 10  /**< Hauteur minimale de la grille, en cases. */
#define NB_CELLS 1200       /**< Nombre de cellules dans les dimensions maximales. */



/** @brief Types de terrain possibles pour une cellule. */
typedef enum {
    TERRAIN_EMPTY,                 /**< Case vide. */
    TERRAIN_WALL_INDESTRUCTIBLE,   /**< Mur qui bloque les explosions et le joueur. */
    TERRAIN_WALL_CRACKED,          /**< Mur destructible par une explosion. */
    TERRAIN_WALL_REINFORCED,       /**< Mur qui devient destructible apres une explosion. */
    TERRAIN_WALL_EXPLOSIVE,        /**< Mur qui declenche une explosion lorsqu'il est touche. */
    TERRAIN_RUBBLE                 /**< Debris traversables comme une case vide. */
} TerrainType;


/** @brief Bonus susceptibles d'etre presents sur une cellule. */
typedef enum {
    BONUS_NONE,                 /**< Aucun bonus. */
    BONUS_MORE_BOMBS,           /**< Augmente le nombre de bombes posables. */
    BONUS_MORE_EXPLOSION,       /**< Augmente la portee des explosions. */
    BONUS_SPECIAL_DESTRUCTION,  /**< Donne une bombe a explosion puissante. */
    BONUS_SPECIAL_SQUARE        /**< Donne une bombe a explosion carree. */
} BonusType;


/** @brief Etat complet d'une case de la grille. */
typedef struct {
    TerrainType terrain;        /**< Type de terrain. */
    BonusType bonus;            /**< Bonus present, ou BONUS_NONE. */

    int joueur_id;              /**< Identifiant du joueur, ou -1 si la case est inoccupee. */
    Bombe bombe;                /**< Etat de la bombe associee a la case. */
    
    int explosion_timer;        /**< Duree restante d'affichage de l'explosion. */
} Cell;

/** @brief Grille rectangulaire contenant les cases du niveau. */
typedef struct {
    int width;      /**< Largeur effective, en cases. */
    int height;     /**< Hauteur effective, en cases. */
    int has_borders;/**< Indique si le niveau comporte des bordures. */
    
    Cell cells[MAX_GRID_HEIGHT][MAX_GRID_WIDTH]; /**< Cases indexees par [ligne][colonne]. */
} Grid;

/*Fonctions :*/

/** @brief Remet a l'etat vide toutes les cases de la capacite maximale.
 *  @param[out] grid Grille a reinitialiser.
 */
void clear_grid(Grid *grid);                               /*  - Remplit de CELL_EMPTY */
/** @brief Initialise une grille de jeu et construit son terrain de depart.
 *  @param[out] grid Grille a initialiser.
 *  @param has_borders Active ou non les murs de bordure.
 */
void init_grid(Grid *grid, int has_borders);                      /*  - Initialise tableau */
/** @brief Retourne la case situee a la position indiquee.
 *  @param grid Grille consultee.
 *  @param p Coordonnees de la case.
 *  @return Copie de la cellule a cette position.
 */
Cell get_cell(Grid grid, Position p);                             /*  - Lecture cellule */
/** @brief Modifie le terrain d'une case.
 *  @param grid Grille a modifier.
 *  @param p Coordonnees de la case.
 *  @param type Nouveau type de terrain.
 */
void set_cell_Terrain(Grid *grid, Position p, TerrainType type);  /*  - Écriture cellule Terrain */
/** @brief Modifie le bonus d'une case.
 *  @param grid Grille a modifier.
 *  @param p Coordonnees de la case.
 *  @param type Nouveau type de bonus.
 */
void set_cell_Bonus(Grid *grid, Position p, BonusType type);      /*  - Écriture cellule Bonus */
Cell get_cell(Grid grid, Position p);                             /*  - Lecture cellule */
void set_cell_Terrain(Grid *grid, Position p, TerrainType type);  /*  - Écriture cellule Terrain */

#endif
