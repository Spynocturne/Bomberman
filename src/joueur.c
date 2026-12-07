#include "../include/joueur.h"
#include "../include/grille.h"
#include "../include/position.h"
#include "../include/ajout_bonus.h"

void init_joueur(Joueur*j){
    j->id = 0;
    j->p.x = 1; /*on initi la position a x = 0 et y = 0*/
    j->p.y = 1;
    j->nb_bombe_active = 0; /*le joueur commence avec 0 bombe active*/
    j->nb_bombe_max = MIN_BOMBS;
    j->nb_special_destruction = 0;
    j->nb_special_square = 0;
    j->explosion.taille_explosion = 2; /*dans le jeu la distance etait de 2 */
    j->etat = JOUEUR_VIVANT; /*evidemment le joueur commence vivant*/
    j->score = 0;
}


int deplacement_valide(Grid*grid, Position p){ /* verifie que le joueur ne depasse les limites du terrain */
    int valide = 0;

    if (p.x >= 0 && p.x < grid->width &&
        p.y >= 0 && p.y < grid->height &&
        grid->cells[p.y][p.x].bombe.etat == BOMBE_INACTIVE) {
        switch (grid->cells[p.y][p.x].terrain) {
            case TERRAIN_EMPTY:
                valide = 1;
                break;
            case TERRAIN_RUBBLE:
                valide = 1;
                break;
            case TERRAIN_WALL_INDESTRUCTIBLE:
                valide = 0;
                break;
            case TERRAIN_WALL_CRACKED:
                valide = 0;
                break;
            case TERRAIN_WALL_REINFORCED:
                valide = 0;
                break;
            case TERRAIN_WALL_EXPLOSIVE:
                valide = 0;
                break;
            default:
                valide = 0;
                break;
        }
    }

    return valide;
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
        ajout_bonus(grid, j);
        deplacement_possible = 1;
    }

    return deplacement_possible;
}
