#include "coordonnee.h"
#include "bombe.h"
#include "explois"

typedef struct{
    position p;
    int nb_bombe_posable;
    int nb_bombe_max;
    Bombe B;
}Joueur;