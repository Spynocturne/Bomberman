#ifndef MENU_H
#define MENU_H

/**
 * @file menu.h
 * @brief Choix disponibles dans le menu principal.
 */

/** @brief Action selectionnee dans le menu principal. */
typedef enum {
    MENU_RIEN, /**< Aucun bouton reconnu. */
    MENU_NOUVELLE_PARTIE, /**< Demarrer une nouvelle partie. */
    MENU_CHARGER_PARTIE, /**< Ouvrir le menu de chargement. */
    MENU_MEILLEURS_SCORES, /**< Afficher le classement. */
    MENU_QUITTER /**< Quitter le jeu. */
} choix_menu;

/** @brief Affiche le menu principal et attend un clic.
 *  @return Choix correspondant au bouton selectionne, ou MENU_RIEN.
 */
choix_menu afficher_menu();

#endif