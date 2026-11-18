#include "joueur.h"


void init_joueur(Joueur*j){
    j->p.x = 0; /*on initi la position a x = 0 et y = 0*/
    j->p.y = 0;
    j->nb_bombe_active = 0; //le joueur commence avec 0 bombe active
    j->nb_bombe_max = 10; //de memoire on a dit qu'il avait 10 bombes max
    j-> explosion.taille_explosion = 2; //dans le jeu la distance etait de 2 
    j->etat = JOUEUR_VIVANT; //evidemment le joueur commence vivant
}


int deplacement_libre(Grid*grid, position j);



int deplacer(Grid*grid, Joueur*j, int x, int y);