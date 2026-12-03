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
} BombeTouche;

typedef enum {
    BOMBE_TYPE_NORMALE,
    BOMBE_TYPE_PUISSANTE,
    BOMBE_TYPE_CARREE
} BombeType;

typedef struct {
    short joueur_id;          /* Identifiant du joueur ayant posé la bombe pour lui rendre une bombe */
    time_t heure_placement;   /*Moment ou placer */
    BombeEtat etat;
    BombeType type;
    Explosion niv_explosion;  /* Portée de l'explosion de cette bombe */
    BombeTouche touche;
} Bombe;




#endif
