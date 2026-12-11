#ifndef BOMBE_H
#define BOMBE_H

/**
 * @file bombe.h
 * @brief Constantes et types representant les bombes et leurs explosions.
 */

#include <time.h>

#define BOMB_FUSE_SECONDS 3  /**< Temp avant explosion, en secondes. */
#define MAX_BOMBS 10         /**< Nombre maximal de bombes ou bonus de bombe. */
#define MIN_BOMBS 1          /**< Nombre initial minimal de bombes posables. */
#define MAX_EXPLOSION 10     /**< Portee max d'une explosion, en cases. */
#define MIN_EXPLOSION 1      /**< Portee min d'une explosion, en cases. */
#define RAYON_BOMBE_CARRE_INITIAL 1
#define MAX_RAYON_BOMBE_CARRE 2

/** @brief Presence ou absence d'une bombe. */
typedef enum {
    BOMBE_INACTIVE, /**< Aucune bombe active sur la case. */
    BOMBE_ACTIVE    /**< Bombe en attente de son explosion. */
} BombeEtat;


/** @brief Portee d'explosion associee a un joueur ou a une bombe. */
typedef struct {
    short taille_explosion; /**< Portee en cases. */
} Explosion;


/** @brief Indique si une bombe a ete touchee par une explosion. */
typedef enum {
    BOMBE_NON_TOUCHE, /**< La bombe attend son delai prévue. */
    BOMBE_TOUCHE      /**< La bombe doit exploser immediatement. */
} BombeTouche;

/** @brief Bombes disponible dans le jeu. */
typedef enum {
    BOMBE_TYPE_NORMALE,   /**< Explosion dans les quatre directions, arretee par les murs. */
    BOMBE_TYPE_PUISSANTE, /**< Explosion speciale qui traverse les murs destructibles et renforcee. */
    BOMBE_TYPE_CARREE     /**< Explosion couvrant une zone carree. */
} BombeType;

/** @brief Etat complet d'une bombe posee sur la grille. */
typedef struct {
    short joueur_id;         /**< Identifiant du joueur proprietaire de la bombe. Pour lui rendre. */
    time_t heure_placement;  /**< Heure de pose utilisee pour calculer le delai. */
    BombeEtat etat;          /**< Indique si la bombe est active. */
    BombeType type;          /**< Type d'explosion declenchee. */
    Explosion niv_explosion; /**< Portee memorisee a la pose de la bombe. */
    BombeTouche touche;      /**< Indique si une reaction en chaine est requise. */
} Bombe;




#endif
