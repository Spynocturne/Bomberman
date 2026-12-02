#include "../include/gestion_bombe.h"
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/position.h"
#include <time.h>

/*Si le joueur a une bombe posable dans l'inventaire + n'as pas de bombe + que l'endroit est vide sa renvoie 1 sinon 0 et vérifie */
int verif_pose_bombe(Grid grid,  Joueur j, Position p){
    int res = 0;

    if (p.x >= 0 && p.x < grid.height &&
        p.y >= 0 && p.y < grid.width) {
    
        if((j.nb_bombe_active < j.nb_bombe_max) &&
           (grid.cells[p.x][p.y].bombe.etat == BOMBE_INACTIVE) &&
           (grid.cells[p.x][p.y].terrain == TERRAIN_EMPTY))

            res = 1;
    }
       
    return res;
}

/*Modifie la grille pour y mettre la bombe et retire une bombe au joueur
  gcc -W -Wall -std=c89 -pedantic -O2 src/gestion_bombe.c -o test */
void poser_bombe(Grid *grid,  Joueur *j, Position p){
    if(verif_pose_bombe(*grid, *j, p)){
        grid->cells[p.x][p.y].bombe.etat = BOMBE_ACTIVE;
        grid->cells[p.x][p.y].bombe.heure_placement = time(NULL);
        grid->cells[p.x][p.y].bombe.touche = BOMBE_NON_TOUCHE;
        grid->cells[p.x][p.y].bombe.niv_explosion = j->explosion;
        j->nb_bombe_active++;
    }
}


/*Verifie si la bombe dois exploser, et renvoie 1 si oui 0 sinon*/
int verif_explosion(Bombe b){
    int res = 0;
    if(((time(NULL) - b.heure_placement) >= BOMB_FUSE_SECONDS) || b.touche == BOMBE_TOUCHE)
        res = 1;
    return res;
}

/*gere comment reagis un Terrain a une explosion*/
TerrainType result_explosion(TerrainType terrain){
    TerrainType res;
    switch (terrain) {  
    case TERRAIN_WALL_REINFORCED :
        res = TERRAIN_WALL_CRACKED;
        break;
    case TERRAIN_WALL_INDESTRUCTIBLE:
        res = TERRAIN_WALL_INDESTRUCTIBLE;
        break;
    case TERRAIN_WALL_EXPLOSIVE:
        res = TERRAIN_EMPTY;
        break;
    case TERRAIN_RUBBLE:
        res = TERRAIN_RUBBLE;
        break;
    default:
        res = TERRAIN_EMPTY;
    }
    return res;
}

/*fait l'explosionn vers un sens 1 = Ouest; 2 = Est; 3 = Sud; 4 = Nord */

void explosion_direction(Grid grid, Position p, short sens)
{
    int dx = 0, dy = 0;
    int i;
    int x, y;
    int portee;
    int continuer = 1;

    portee = grid.cells[p.x][p.y].bombe.niv_explosion.taille_explosion;

    switch (sens)
    {
    case 1: /*Ouest*/
        dx = -1; dy = 0;
        break;
    case 2: /* Est*/
        dx = 0; dy = 1;
        break;
    case 3: /* Sud*/
        dx = 1; dy = 0;
        break;
    case 4: /* Nord*/
        dx = -1; dy = 0;
        break;
    default:
        continuer = 0;
    }

    i = 0;
    while (i <= portee && continuer) /* Tant qu'il a de la portee et qu'il est pas arreter*/
    {
        x = p.x + dx * i;
        y = p.y + dy * i;

        if (x < 0 || x >= grid.height || y < 0 || y >= grid.width) /* si en dehors des limites */
            continuer = 0;

        else if (grid.cells[x][y].terrain != TERRAIN_RUBBLE        /* si terrain non vide */
                 && grid.cells[x][y].terrain != TERRAIN_EMPTY)
            continuer = 0;

        else
        {
            grid.cells[x][y].explosion_timer = 1;

            if (grid.cells[x][y].bombe.etat == BOMBE_ACTIVE)
                grid.cells[x][y].bombe.touche = BOMBE_TOUCHE;
        }

        i++;
    }
}

/* explose dans toutes les direction*/
void explosion(Grid grid, Position p){
    explosion_direction(grid, p, 1);
    explosion_direction(grid, p, 2);
    explosion_direction(grid, p, 3);
    explosion_direction(grid, p, 4);
}

/* gestion des bombes */

void gerer_bombes(Grid *grid, Joueur *j) {

    int x;
    int y;
    Position p;

    for (x = 0; x < grid->height; x++) {

        for (y = 0; y < grid->width; y++) {

            if (grid->cells[x][y].bombe.etat == BOMBE_ACTIVE) {

                if (verif_explosion(grid->cells[x][y].bombe)) {

                    p.x = x;
                    p.y = y;

                    explosion(*grid, p);

                    grid->cells[x][y].bombe.etat = BOMBE_INACTIVE;

                    if (j->nb_bombe_active > 0) {
                        j->nb_bombe_active--;
                    }
                }
            }
        }
    }
}