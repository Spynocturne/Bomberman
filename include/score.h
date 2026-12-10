#ifndef SCORE_H
#define SCORE_H
/**
 * @file score.h
 * @brief Structure et fonctions de gestion du classement des scores.
 */

#define NB_SCORE 10 /**< Nombre de scores affiches et conserves dans le classement. */

/** @brief Entree du classement des meilleurs scores. */
typedef struct{
    char nom_joueur[50]; /**< Nom du joueur, termine par un caractere nul. */
    int score_b; /**< Valeur du score. */
} Score;

/** @brief Initialise les entrees d'un classement.
 *  @param tab Tableau a initialiser.
 *  @param n Nombre d'entrees a initialiser.
 */
void init_classement(Score tab[], int n);
/** @brief Trie les entrees par score decroissant.
 *  @param tab Tableau a trier.
 *  @param n Nombre d'entrees a trier.
 */
void score_trier(Score tab[], int n);

/** @brief Charge le classement depuis le fichier scores.txt.
 *  @param tab Tableau recevant les scores.
 *  @param n Nombre maximal d'entrees a charger.
 *  @return 1 si des donnees ont ete lues, 0 si le fichier ne peut pas etre ouvert.
 */
int score_charger(Score tab[], int n);

/** @brief Enregistre le classement dans le fichier scores.txt.
 *  @param tab Tableau des scores a enregistrer.
 *  @param n Nombre d'entrees a examiner.
 *  @return 1 si l'ecriture et la fermeture du fichier reussissent, 0 sinon.
 */
int score_sauvegarder(Score tab[], int n);

/** @brief Insere un score s'il entre dans les n meilleures places.
 *  @param tab Classement a modifier.
 *  @param n Nombre de places disponibles.
 *  @param nom Nom du joueur.
 *  @param score Score a inserer.
 *  @return 1 si le score a ete insere, 0 sinon.
 */
int ajouter_score(Score tab[], int n, char nom[], int score);

#endif