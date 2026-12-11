#ifndef GESTION_BOMBE_H
#define GESTION_BOMBE_H

/**
 * @file gestion_bombe.h
 * @brief Operations de pose, de declenchement et de gestion des bombes.
 */

#include "bombe.h"
#include "grille.h"
#include "joueur.h"


/** @brief Verifie si le joueur peut poser une bombe a la position donnee.
 *  @param grid Grille consultee.
 *  @param j Joueur qui souhaite poser la bombe.
 *  @param p Case ou la bombe serait posee.
 *  @return 1 si la pose est possible, 0 sinon.
 */
int verif_pose_bombe(const Grid *grid, const Joueur *j, Position p);

/** @brief Pose une bombe normale si les conditions sont reunies.
 *  @param grid Grille modifiee.
 *  @param j Joueur dont l'inventaire est modifie.
 *  @param p Position de pose.
 */
void poser_bombe(Grid *grid,  Joueur *j, Position p);

/** @brief Pose une bombe puissante si le joueur en possede une.
 *  @param grid Grille modifiee.
 *  @param j Joueur dont l'inventaire est modifie.
 *  @param p Position de pose.
 */
void poser_bombe_puissante(Grid *grid, Joueur *j, Position p);

/** @brief Pose une bombe carree si le joueur en possede une.
 *  @param grid Grille modifiee.
 *  @param j Joueur dont l'inventaire est modifie.
 *  @param p Position de pose.
 */
void poser_bombe_carre(Grid *grid, Joueur *j, Position p);

/** @brief Verifie si le temp accordee est ecoulee ou si la bombe a ete touchee.
 *  @param b Bombe a verifier.
 *  @return 1 si elle doit exploser, 0 sinon.
 */
int verif_explosion(Bombe b);

/** @brief Calcule l'etat d'un terrain apres une explosion normale.
 *  @param terrain Type de terrain avant l'explosion.
 *  @return Type de terrain apres l'explosion.
 */
TerrainType result_explosion(TerrainType terrain);

/** @brief Propage une explosion dans une direction.
 *  @param grid Grille modifiee par l'explosion.
 *  @param j Joueur credite des destructions.
 *  @param p Position de la bombe.
 *  @param sens Direction numerotee de 1 a 4 (ouest, est, sud, nord).
 */
void explosion_direction(Grid *grid, Joueur *j, Position p, short sens);

/** @brief Declenche une explosion normale et applique ses effets.
 *  @param grid Grille modifiee.
 *  @param j Joueur auquel attribuer les destructions.
 *  @param p Position de la bombe.
 */
void explosion(Grid *grid, Joueur *j, Position p);

/** @brief Met a jour les explosions, les bombes et l'etat de mort du joueur.
 *  @param grid Grille a mettre a jour.
 *  @param j Joueur concerne.
 */
void gerer_bombes(Grid *grid, Joueur *j);

void explosion_mur(Grid *grid, Joueur *j, Position p);

#endif
