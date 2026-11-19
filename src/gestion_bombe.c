#include "../include/gestion_bombe.h"

/*Si le joueur a une bombe posable dans l'inventaire + n'as pas de bombe + que l'endroit est vide sa renvoie 1 sinon 0 et vérifie */
int verif_pose_bombe(Grid grid,  Joueur j, position p){
    int res = 0;
    
    if((j.nb_bombe_active < j.nb_bombe_max) ||
       (grid.cells[p.x][p.y].bombe.etat == BOMBE_INACTIVE) ||
       (grid.cells[p.x][p.y].terrain == TERRAIN_EMPTY)
        )
        res = 1;
    return res;
}

/*Modifie la grille pour y mettre la bombe et retire une bombe au joueur
  gcc -W -Wall -std=c89 -pedantic -O2 src/gestion_bombe.c -o test */
void pose_bombe(Grid grid,  Joueur j, position p){
    if(verif_pose_bombe(grid, j, p)){
        grid.cells[p.x][p.y].bombe.etat = BOMBE_ACTIVE;
        grid.cells[p.x][p.y].bombe.heure_placement = time(NULL);
    }
}


/*Verifie si la bombe dois exploser, et renvoie 1 si oui 0 sinon*/
int verif_explosion(Bombe b){
    int res = 0;
    if((time(NULL) - b.heure_placement) >= BOMB_FUSE_SECONDS)
        res = 1;
    return res;
}

/*gere comment reagis un Terrain a une explosion*/
TerrainType result_explosion(TerrainType terrain){
    TerrainType res;
    switch (terrain) {  
        case TERRAIN_WALL_REINFORCED :
            res = TERRAIN_CRAKED;
            break;
        case TERRAIN_WALL_INDESTRUCTIBLE:
            res = TERRAIN_WALL_INDESTRUCTIBLE;
            break;
        case TERRAIN_WALL_EXPLOSIVE:
            res = TERRAIN_EMPTY;
        default:
            res = TERRAIN_EMPTY;
    }
}

/*fait l'explosionn vers un sens 1 = Nord; 2 = Est = ->; 3 = Sud; 4 = Ouest = <- */
void explosion_direction(Grid grid, position p, short sens){
    int i, j, limite;
    switch (sens) 
        case 1 : 
            j = p.y;
            limite = p.x + grid.cells[p.x][p.y];
            for(i = p.x; i >= 0 ||)

/*Crée l'explosion de la bombe et agis les destruction en consequence */
void explosion_bombe(Grid grid, position p){
    
}

