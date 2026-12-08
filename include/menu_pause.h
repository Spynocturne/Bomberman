#ifndef MENU_PAUSE_H
#define MENU_PAUSE_H

/**
 * @file menu_pause.h
 * @brief Actions proposees dans le menu de pause.
 */

/** @brief Action selectionnee dans le menu de pause. */
typedef enum {
    PAUSE_REPRENDRE,     /**< Reprendre la partie en cours. */
    PAUSE_SAUVEGARDER,   /**< Ouvrir le choix d'emplacement de sauvegarde. */
    PAUSE_CHARGER,       /**< Charger une autre partie. */
    PAUSE_MENU_PRINCIPAL /**< Quitter la partie vers le menu principal. */
} choix_pause;

/** @brief Affiche le menu de pause et retourne l'action choisie.
 *  @param message Message optionnel a afficher sous les boutons.
 *  @return Action selectionnee.
 */
choix_pause afficher_menu_pause(char *message);

#endif
