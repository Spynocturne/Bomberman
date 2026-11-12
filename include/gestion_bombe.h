#ifndef GESTION_BOMBE_H
#define GESTION_BOMBE_H

#include "position.h"
#include "bombe.h"
#include "grille.h"
#include "joueur.h"

/*
typedef struct {
    Bombe bombes[MAX_BOMBS];
    int demande_en_attente;    /* Demande de pose en attente *
    position demande_position; /* La postion en attente d'être libérer *
} GestionBombes;
*/

/***************************************************
******************FONCTION**************************
*****************************************************/

/*Si le joueur a une bombe posable dans l'inventaire + que l'endroit est vide + n'as pas de bombe sa renvoie 1 sinon 0 et vérifie */
int verif_pose_bombe(Grid grid,  Joueur J, position p);

/*Modifie la grille pour y mettre la bombe et retire une bombe au joueur */
void pose_bombe(Grid grid,  Joueur J, position p);

/*Verifie si la bombe dois exploser, et renvoie 1 si oui 0 sinon*/
int verif_explosion(Bombe b);

/*Crée l'explosion de la bombe et agis les destruction en consequence */
void explosion_bombe(Grid grid, position p);


#endif