#include "position.h"
#include "bombe.h"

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