#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H
#define FICHIER_SAUVEGARDE "sauvegarde.dat"
#define VERSION_SAUVEGARDE 1
#include "grille.h"
#include "joueur.h"

typedef struct {
    char signature[8];
    unsigned int version;
    time_t date_sauvegarde;
    Grid grille;
    Joueur joueur;
} DonneesSauvegarde;

int sauvegarder_partie(const Grid *grille, const Joueur *joueur);
int charger_partie(Grid *grille, Joueur *joueur);

#endif
