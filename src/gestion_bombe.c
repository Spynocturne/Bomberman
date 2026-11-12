#include "../include/gestion_bombe.h"

/*Si le joueur a une bombe posable dans l'inventaire + que l'endroit est vide + n'as pas de bombe sa renvoie 1 sinon 0 et vérifie */
int verif_pose_bombe(Grid grid,  Joueur J, position p);

/*Modifie la grille pour y mettre la bombe et retire une bombe au joueur */
void pose_bombe(Grid grid,  Joueur J, position p);

/*Verifie si la bombe dois exploser, et renvoie 1 si oui 0 sinon*/
int verif_explosion(Bombe b);

/*Crée l'explosion de la bombe et agis les destruction en consequence */
void explosion_bombe(Grid grid, position p);


/*ALLEZ FOUILLEZ bombe.c IL Y AS PEUT ËTRE DES FONCTIONS UTILE, A TERME bombe.c SERA SUPR*/