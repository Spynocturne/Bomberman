#include "../include/gestion_victoire.h"
#include "../include/niveau.h"

int verifie_tous_murs_detruit(Grid *grille){
    return compte_bloc(grille) == 0;
}

