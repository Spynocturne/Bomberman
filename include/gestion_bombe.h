#ifndef GESTION_BOMBE_H
#define GESTION_BOMBE_H


#include "bombe.h"
#include "grille.h"
#include "joueur.h"


/****************************************************
******************      FONCTION     ****************
****************************************************/

/*Si le joueur a une bombe posable dans l'inventaire + que l'endroit est vide + n'as pas de bombe sa renvoie 1 sinon 0 et vérifie */
int verif_pose_bombe(const Grid *grid, const Joueur *j, Position p);

/*Modifie la grille pour y mettre la bombe et retire une bombe au joueur */

void poser_bombe(Grid *grid,  Joueur *j, Position p);
void poser_bombe_puissante(Grid *grid, Joueur *j, Position p);
void poser_bombe_carre(Grid *grid, Joueur *j, Position p);

/*Verifie si la bombe dois exploser, et renvoie 1 si oui 0 sinon*/
int verif_explosion(Bombe b);

/*gere comment reagis un Terrain a une explosion*/
TerrainType result_explosion(TerrainType terrain);

/*fait l'explosionn vers un sens 1 = Ouest; 2 = Est; 3 = Sud; 4 = Nord */
void explosion_direction(Grid *grid, Joueur *j, Position p, short sens);

/*Crée l'explosion de la bombe et agis les destruction en consequence */
void explosion(Grid *grid, Joueur *j, Position p);

void gerer_bombes(Grid *grid, Joueur *j);

#endif
