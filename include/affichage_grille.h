#ifndef AFFICHAGE_GRILLE_H
#define AFFICHAGE_GRILLE_H

/**
 * @file affichage_grille.h
 * @brief Interface d'affichage de la grille, des objets et des joueurs.
 *
 * Ce module charge les images utilisees par l'interface graphique, affiche
 * les cases de la grille avec la bibliotheque MLV, puis libere les ressources
 * chargees en memoire.
 */

#include <MLV/MLV_all.h>
#include "grille.h"
#include "joueur.h"

/**
 * @brief Ensemble des images necessaires a l'affichage de la grille.
 *
 * Chaque pointeur peut valoir NULL si une image n'a pas pu etre chargee.
 * Les fonctions d'affichage utilisent alors une forme geometrique de couleur
 * comme solution de repli.
 */
typedef struct {
    MLV_Image *mur_indestructible; /**< Image des murs indestructibles. */
    MLV_Image *mur_destructible;   /**< Image des murs destructibles. */
    MLV_Image *sol;                /**< Image des cases vides. */
    MLV_Image *personnage;         /**< Image du personnage joueur. */
    MLV_Image *bombe;              /**< Image d'une bombe normale. */
    MLV_Image *mur_renforce;       /**< Image d'un mur renforce. */
    MLV_Image *debris;             /**< Image d'une case en debris. */
    MLV_Image *explosion;          /**< Image d'une explosion. */
    MLV_Image *bombe_puissante;    /**< Image d'une bombe puissante. */
    MLV_Image *bombe_carre;        /**< Image d'une bombe carree. */
    MLV_Image *bonus_bombes;       /**< Image du bonus de bombes. */
    MLV_Image *bonus_portee;       /**< Image du bonus de portee. */
    MLV_Image *bonus_puissante;    /**< Image du bonus bombe puissante. */
    MLV_Image *bonus_carre;        /**< Image du bonus bombe carree. */
} Assets_Grille;

/**
 * @brief Charge et redimensionne toutes les images de la grille.
 *
 * Les chemins sont resolus depuis le repertoire de lancement du programme.
 * Chaque image est chargee independamment et peut rester NULL en cas d'echec.
 *
 * @param[out] assets Structure dans laquelle les pointeurs d'images sont stockes.
 *
 * @see liberer_assets_grille()
 */
void charger_assets_grille(Assets_Grille *assets);

/**
 * @brief Affiche l'ensemble de la grille sur la fenetre MLV.
 *
 * Parcourt les lignes et les colonnes, puis dessine le terrain, les bonus,
 * les explosions, les bombes et le contour de chaque case. Une case mesure
 * TAILLE_CASE pixels de cote.
 *
 * @param grille Grille contenant le terrain et les objets a afficher.
 * @param assets Images utilisees pour le rendu.
 */
void afficher_grille(Grid grille, Assets_Grille assets);

/**
 * @brief Libere toutes les images chargees par charger_assets_grille().
 *
 * Les pointeurs de @p assets sont remis a NULL apres chaque liberation afin
 * d'eviter qu'une seconde liberation utilise une adresse invalide.
 *
 * @param[in,out] assets Structure contenant les images a liberer.
 *
 * @pre Les images doivent avoir ete chargees ou initialement mises a NULL.
 */
void liberer_assets_grille(Assets_Grille *assets);

/**
 * @brief Affiche un joueur sur la grille.
 *
 * La position du joueur est convertie depuis des coordonnees de cases vers
 * des coordonnees en pixels. Si l'image du personnage est absente, un
 * rectangle rouge sert de representation de secours. Les ressources
 * graphiques du joueur sont passees dans le second parametre.
 *
 * @param j Joueur dont la position est affichee.
 */
void afficher_joueur(Joueur j, Assets_Grille);

#endif
