#ifndef JOUEUR_H
#define JOUEUR_H

#include "position.h"
#include "bombe.h"

#define NB_JOUEUR_MAX 2 /* Nombre de joueur max*/

typedef enum {
    JOUEUR_MORT,
    JOUEUR_VIVANT
} JoueurEtat;

typedef struct{
    short id;
    position p;
 
    short nb_bombe_active; /* combien de bombes le joueur a poser */
    short nb_bombe_max;     /* nombre max de bombes que le joueur peut avoir */
    Explosion explosion;  /* distance d'explosion des bombes du joueur */
    
    JoueurEtat etat;             /* 0 lorsque le joueur est mort 1 lorsque le joueur est vivant */
} Joueur;

void init_joueur(Joueur j, position debut);
int deplacement_libre(Grid grid, position j);
int deplacer(Grid grid, Joueur j, int x, int y);
int ramasser_bonus(Grid grid, Joueur j);


#endif
