#ifndef JEU_H
#define JEU_H
/**
 * @file jeu.h
 * @brief Etats et informations generales d'une partie.
 */

/** @brief Etats possibles du cycle de vie du jeu. */
typedef enum {
    JEU_EN_COURS, /**< Une partie est en cours. */
    JEU_TERMINE, /**< La partie est terminee. */
    JEU_GAGNE, /**< Le joueur a gagne. */
    JEU_PERDU, /**< Le joueur a perdu. */
    JEU_PAUSE, /**< La partie est en pause. */
} JeuEtat;

/** @brief Resume de l'etat et de la progression du jeu. */
typedef struct {
    int temps; /**< Temps ecoule dans la partie. */
    int niveau; /**< Numero du niveau courant. */
    int score; /**< Score du joueur. */
    JeuEtat etat; /**< Etat courant du jeu. */
} Jeu;


#endif