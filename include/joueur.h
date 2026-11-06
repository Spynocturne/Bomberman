#include "coordonnee.h"
#include "bombe.h"
#include "explois"


typedef struct{
    position p;
    int nb_bombe_posable; /* combien de bombes le joueur a poser */
    int nb_bombe_max; /* nombre max de bombes que le joueur peut avoir */
    Bombe B;
    int etat; /* 0 lorsque le joueur est mort 1 lorsque le joueur est vivant */
} Joueur;