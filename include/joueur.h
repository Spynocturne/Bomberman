#ifndef JOUEUR_H
#define JOUEUR_H

#include "position.h"
#include "bombe.h"
#include "grille.h"


#define NB_JOUEUR_MAX 1 /* Nombre de joueur max*/

typedef enum {
    JOUEUR_MORT,
    JOUEUR_VIVANT
} JoueurEtat;

typedef struct{
    short id;
    position p;
 
    short nb_bombe_active; /* combien de bombes le joueur a poser */
    short nb_bombe_max;     /* nombre max de bombes que le joueur peut avoir */
    short invincibilite; /*le temps d'invincibilite du joueur avec le bonus*/
    short nb_special_destruction; /*le nb de bombe bonus pour les explosion non limite par les murs*/
    short nb_special_square; /*le nb de bombe bonus d'explosion carre*/
        
    Explosion explosion;  /* distance d'explosion des bombes du joueur */
    
    JoueurEtat etat;             /* 0 lorsque le joueur est mort 1 lorsque le joueur est vivant */
} Joueur;

void init_joueur(Grid * grid, Joueur * j);
int deplacement_valide(Grid*grid, position p);
int avancer_joueur(Grid *grid, Joueur *j, int x, int y);


#endif
