#include "../include/joueur.h"
#include "../include/grille.h"

void init_joueur(Grid*grid, Joueur*j){
    j->p.x = 0; /*on initi la position a x = 0 et y = 0*/
    j->p.y = 0;
    j->nb_bombe_active = 0; /*le joueur commence avec 0 bombe active*/
    j->nb_bombe_max = 10; /*de memoire on a dit qu'il avait 10 bombes max*/
    j-> explosion.taille_explosion = 2; /*dans le jeu la distance etait de 2 */
    j->etat = JOUEUR_VIVANT; /*evidemment le joueur commence vivant*/
}


int deplacement_valide(Grid*grid, position p){ /* verifie que le joueur ne depasse les limites du terrain */
    int vide = 0; /* case pas vide */
    if (p.x < 0 || p.x >= MAX_GRID_WIDTH || p.y < 0 || p.y >= MAX_GRID_HEIGHT){
        vide = 0;
    }
    else if (grid->cells[p.y][p.x].terrain == TERRAIN_EMPTY || grid->cells[p.y][p.x].terrain == TERRAIN_RUBBLE){ /* case vide */
        vide = 1;
    }
    return vide;
}

int avancer_joueur(Grid *grid, Joueur *j, int x, int y) {
    position p;
    int deplacement_possible = 0; /* Par defaut le deplacement est impossible */

    /* Calcule la nouvelle position du joueur*/
    p.x = j->p.x + x;
    p.y = j->p.y + y;

    /* Verifie si le déplacement est possible */
    if (deplacement_valide(grid, p) == 1) {
        j->p.x = p.x;
        j->p.y = p.y;
        deplacement_possible = 1;
    }

    return deplacement_possible;
}
