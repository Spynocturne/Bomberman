#ifndef BOMBE_H
#define BOMBE_H

#include "position.h"
#include <time.h>

#define BOMB_FUSE_SECONDS 3  /* Temp entre placement et explosion */
#define MAX_BOMBS 10         /* Nombre max de bombes */
#define MIN_BOMBS 1          /* Nombre min de bombes */
#define MAX_EXPLOSION 10     /* Porte max explosion */
#define MIN_EXPLOSION 1      /* Porte min explosion */

/* Les différents états d'une bombe */
typedef enum {
    BOMBE_INACTIVE, /* aucune bombe. */
    BOMBE_ACTIVE,   /* bombe en attente*/
    BOMBE_EXPLODING /* bombe dont l'explosion est en cours de traitement.*/
} BombeEtat;


 /* Portée des explosions du joueur */
typedef struct {
    short taille_explosion;   
} Explosion;


typedef struct {s
    short joueur_id;          /* Identifiant du joueur ayant posé la bombe pour lui rendre une bombe */
    position p;               /*Position Bombe*/
    time_t heure_placement;   /*Moment ou placer */
    BombeEtat etat;
    Explosion niv_explosion;  /* Portée de l'explosion de cette bombe */
} Bombe;

/*
typedef struct {
    Bombe bombes[MAX_BOMBS];
    int demande_en_attente;    /* Demande de pose en attente *
    position demande_position; /* La postion en attente d'être libérer *
} GestionBombes;
*/


/*********************************** 
************* FONCTION *************
************************************/


/* Initialise le gestionnaire de bombes */
void initialiser_bombes(GestionBombes gestion);

/* Enregistre une demande de pose */
void demander_bombe(GestionBombes *gestion, int x, int y);

/* Place les bombes et vérifie les explosions */
void actualiser_bombes(
    GestionBombes *gestion,
    Cell grille[MAX_GRID_HEIGHT][MAX_GRID_WIDTH]
);

#endif