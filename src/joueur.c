#include "../include/joueur.h"
#include "../include/grille.h"
#include "../include/position.h"

void init_joueur(Grid *grid, Joueur*j){
    j->p.x = 1; /*on initi la position a x = 0 et y = 0*/
    j->p.y = 1;
    j->nb_bombe_active = 0; /*le joueur commence avec 0 bombe active*/
    j->nb_bombe_max = 10; /*de memoire on a dit qu'il avait 10 bombes max*/
    j-> explosion.taille_explosion = 2; /*dans le jeu la distance etait de 2 */
    j->etat = JOUEUR_VIVANT; /*evidemment le joueur commence vivant*/
}


int deplacement_valide(Grid*grid, Position p){ /* verifie que le joueur ne depasse les limites du terrain */
    int vide = 0; /* case pas vide */
    if (p.x < 0 || p.x >= grid->width || p.y < 0 || p.y >= grid->height){
        vide = 0;
    }
    switch (grid->cells[p.y][p.x].terrain) {

        case TERRAIN_EMPTY:
            vide = 1;
            break;
        case TERRAIN_RUBBLE:
            vide = 1;
            break;
            
        case TERRAIN_WALL_INDESTRUCTIBLE:
            vide = 0;
            break;
        case TERRAIN_WALL_CRACKED:
            vide = 0;
            break;
        case TERRAIN_WALL_REINFORCED:
            vide = 0;
            break;
        case TERRAIN_WALL_EXPLOSIVE:
            vide = 0;
            break;
        default:
            vide = 0;
            break;
    }
    return vide;
}

int avancer_joueur(Grid *grid, Joueur *j, int x, int y) {
    Position p;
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
