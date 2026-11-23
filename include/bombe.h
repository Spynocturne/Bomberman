#ifndef BOMBE_H
#define BOMBE_H

#include <time.h>

#define BOMB_FUSE_SECONDS 3  /* Temp entre placement et explosion */
#define MAX_BOMBS 10         /* Nombre max de bombes */
#define MIN_BOMBS 1          /* Nombre min de bombes */
#define MAX_EXPLOSION 10     /* Porte max explosion */
#define MIN_EXPLOSION 1      /* Porte min explosion */

/* Les différents états d'une bombe */
typedef enum {
    BOMBE_INACTIVE, /* aucune bombe. */
    BOMBE_ACTIVE    /* bombe en attente*/
} BombeEtat;


 /* Portée des explosions du joueur */
typedef struct {
    short taille_explosion;   
} Explosion;


typedef enum {
    BOMBE_NON_TOUCHE, /* ne doit pas exploser de suite */
    BOMBE_TOUCHE      /* doit exploser de suite*/
<<<<<<< HEAD
} BombeDeclanchement; /* J'ai corriger le nom y'avais une erreur de conflit en passant de bombeEtat a BombeDeclanchement */
=======
} BombeTouche;
>>>>>>> 897ba92ae304baee45b92b4771644a5770a8a7ec

typedef struct {
    short joueur_id;          /* Identifiant du joueur ayant posé la bombe pour lui rendre une bombe */
    time_t heure_placement;   /*Moment ou placer */
    BombeEtat etat;
    Explosion niv_explosion;  /* Portée de l'explosion de cette bombe */
    BombeTouche touche;
} Bombe;




#endif