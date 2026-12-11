#ifndef JOUEUR_H
#define JOUEUR_H

/**
 * @file joueur.h
 * @brief Etat et operations de deplacement du joueur.
 */

#include "position.h"
#include "bombe.h"
#include "grille.h"


#define NB_JOUEUR_MAX 1 /**< Nombre maximal de joueurs pris en charge. */

/** @brief Etats possibles du joueur. */
typedef enum {
    JOUEUR_MORT,   /**< Le joueur a ete touche par une explosion. */
    JOUEUR_VIVANT  /**< Le joueur peut encore jouer. */
} JoueurEtat;

/** @brief Donnees de jeu associees au joueur. */
typedef struct{
    short id;   /**< Identifiant du joueur. */
    Position p; /**< Position courante en coordonnees de grille. */
 
    short nb_bombe_active;         /**< Nombre de bombes actives posees par le joueur. */
    short nb_bombe_max;            /**< Nombre max de bombes actives autorisees. */
    short nb_special_destruction;  /**< Nombre de bombes speciales puissantes dispo. */
    short nb_special_square;       /**< Nombre de bombes speciales carrees dispo. */
        
    Explosion explosion; /**< Portee des bombes du joueur. */
    short rayon_bombe_carre;
    
    JoueurEtat etat; /**< Etat courant du joueur. */
    int score; /**< Score accumule pendant la partie. */
} Joueur;

/** @brief Initialise le joueur avec ses valeurs de depart.
 *  @param[out] j Structure du joueur a initialiser.
 */
void init_joueur(Joueur * j);
/** @brief Indique si une position peut etre occupee par le joueur.
 *  @param grid Grille de jeu consultee.
 *  @param p Position a verifier.
 *  @return 1 si la case est accessible, 0 sinon.
 */
int deplacement_valide(Grid *grid, Position p);
/** @brief Tente de deplacer le joueur du decalage donne.
 *  @param grid Grille de jeu.
 *  @param j Joueur a deplacer.
 *  @param x Decalage horizontal en cases.
 *  @param y Decalage vertical en cases.
 *  @return 1 si le deplacement a eu lieu, 0 sinon.
 */
int avancer_joueur(Grid *grid, Joueur *j, int x, int y);


#endif
