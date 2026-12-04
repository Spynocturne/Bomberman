#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "grille.h"
#include "joueur.h"

/* Nombre max d'emplacements de sauvegarde */
#define NB_SAUVEGARDES 4

/* Noms des fichiers de sauvegarde */
#define FICHIER_SAUVEGARDE_1 "sauvegarde1.txt"
#define FICHIER_SAUVEGARDE_2 "sauvegarde2.txt"
#define FICHIER_SAUVEGARDE_3 "sauvegarde3.txt"
#define FICHIER_SAUVEGARDE_4 "sauvegarde4.txt"

/* Fonctions de sauvegarde et de chargement */
int sauvegarder_partie(Grid *grille, Joueur *joueur, int emplacement);

int charger_partie(Grid *grille, Joueur *joueur, int emplacement);

#endif
