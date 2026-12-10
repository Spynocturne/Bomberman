#ifndef POSITION_H
#define POSITION_H

/**
 * @file position.h
 * @brief Type representant une position en coordonnees de grille.
 */

/** @brief Coordonnees entieres d'une case.
 *
 * L'axe x correspond a la colonne et l'axe y a la ligne.
 */
typedef struct{
    int x; /**< Colonne. */
    int y; /**< Ligne. */
} Position;

#endif

