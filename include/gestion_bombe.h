#ifndef GESTION_BOMBE_H
#define GESTION_BOMBE_H


#include "bombe.h"
#include "grille.h"
#include "joueur.h"


/****************************************************
******************      FONCTION     ****************
****************************************************/

/*Si le joueur a une bombe posable dans l'inventaire + que l'endroit est vide + n'as pas de bombe sa renvoie 1 sinon 0 et vérifie */
int verif_pose_bombe(Grid grid,  Joueur J, Position p);

/*Modifie la grille pour y mettre la bombe et retire une bombe au joueur */
void pose_bombe(Grid grid,  Joueur J, Position p);

/*Verifie si la bombe dois exploser, et renvoie 1 si oui 0 sinon*/
int verif_explosion(Bombe b);

/*gere comment reagis un Terrain a une explosion*/
TerrainType result_explosion(TerrainType);

/*Crée l'explosion de la bombe et agis les destruction en consequence */
void explosion_bombe(Grid grid, Position p);


#endif
