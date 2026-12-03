#ifndef MENU_PAUSE_H
#define MENU_PAUSE_H

typedef enum {
    PAUSE_REPRENDRE,
    PAUSE_SAUVEGARDER,
    PAUSE_CHARGER,
    PAUSE_MENU_PRINCIPAL
} choix_pause;

choix_pause afficher_menu_pause(const char *message);

#endif
