#ifndef TEMP_H
#define TEMP_H

/**
 * @file temp.h
 * @brief Types et fonctions utilitaires d'affichage du temps.
 */

/** @brief Alias du type POSIX timespec pour les mesures de temps. */
typedef struct timespec Temps;

/** @brief Affiche periodiquement le temps CPU ecoule sur la sortie standard. */
void display_time(void);
/** @brief Affiche le compteur de temps dans la fenetre MLV.
 *  @param temps Temps a afficher, en secondes.
 */
void afficher_timer(int temps);

#endif