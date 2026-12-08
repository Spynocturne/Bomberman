#ifndef NIVEAU_H
#define NIVEAU_H
/**
 * @file niveau.h
 * @brief Generation et comptage des blocs d'un niveau.
 */

#include "grille.h"

/** @brief Genere un terrain aleatoire dans la grille.
 *  @param grid Grille dont les cases sont modifiees.
 */
void generer_niveau_aleatoire(Grid*grid);
/** @brief Compte les blocs destructibles, renforces et explosifs.
 *  @param grid Grille a parcourir.
 *  @return Nombre de blocs comptabilises.
 */
int compte_bloc(Grid * grid);


#endif