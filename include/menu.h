#ifndef MENU_H
#define MENU_H

typedef enum {
    MENU_RIEN, /* si l'utilisateur ne clique pas sur les boutons sa fait rien */
    MENU_NOUVELLE_PARTIE,
    MENU_CHARGER_PARTIE,
    MENU_MEILLEURS_SCORES,
    MENU_QUITTER
} choix_menu;

choix_menu afficher_menu();

#endif