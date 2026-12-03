/*Gere l'explosion de la bombe carré*/
void explosion_carre(Grid grid, Position p, Joueur j){

    int i, j;
    int co_x, co_y;
    int portee;

    co_x = p.x;
    co_y = p.x
    portee = grid.cells[co_x][co_y].bombe.niv_explosion.taille_explosion;

    for(i = co_x - portee; i <= co_x + portee; i++){
        for(j = co_y - portee; j <= co_y + portee; j++){
            if(i >= 0 && i <= grid(widht) 
            && j >= 0 && j <= grid(height)){
                grid.cells[i][j].terrain = result_explosion(grid.cells[i][j].terrain);
            }


        }
    }
}
    
/*Gere la bombe comment agisse les terrain après une explosion de la bombe puissante*/

TerrainType result_explosion_puissante(TerrainType terrain){
    TerrainType res;
    switch (terrain) {  
    case TERRAIN_WALL_INDESTRUCTIBLE:
        res = TERRAIN_WALL_INDESTRUCTIBLE;
        break;
    default:
        res = TERRAIN_EMPTY;
    }
    return res;
}

