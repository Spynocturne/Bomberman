#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

/**
 * @file sauvegarde.h
 * @brief Interface de sauvegarde et de restauration des parties.
 */

#include "grille.h"
#include "joueur.h"

/** Nombre maximal d'emplacements de sauvegarde disponibles. */
#define NB_SAUVEGARDES 4

/** Fichiers utilises pour stocker les emplacements de sauvegarde. */
#define FICHIER_SAUVEGARDE_1 "sauvegarde1.txt"
#define FICHIER_SAUVEGARDE_2 "sauvegarde2.txt"
#define FICHIER_SAUVEGARDE_3 "sauvegarde3.txt"
#define FICHIER_SAUVEGARDE_4 "sauvegarde4.txt"

/**
 * @brief Ecrit l'etat de la grille et du joueur dans un emplacement.
 * @param grille Grille a sauvegarder.
 * @param joueur Joueur a sauvegarder.
 * @param emplacement Numero d'emplacement, de 1 a NB_SAUVEGARDES.
 * @return 1 en cas de succes, 0 si les parametres ou l'ecriture sont invalides.
 */
int sauvegarder_partie(Grid *grille, Joueur *joueur, int emplacement);

/**
 * @brief Charge une sauvegarde et restaure la grille et le joueur.
 * @param grille Grille recevant l'etat charge.
 * @param joueur Joueur recevant l'etat charge.
 * @param emplacement Numero d'emplacement, de 1 a NB_SAUVEGARDES.
 * @return 1 en cas de succes, 0 si le fichier est invalide ou inaccessible.
 */
int charger_partie(Grid *grille, Joueur *joueur, int emplacement);

#endif
