#include <MLV/MLV_all.h>
#include "../include/menu_pause.h"

#define LARGEUR_FENETRE 760
#define HAUTEUR_FENETRE 760
#define LARGEUR_BOUTON 360
#define HAUTEUR_BOUTON 72

choix_pause afficher_menu_pause(const char *message)
{
    const char *libelles[4] = {
        "Reprendre",
        "Sauvegarder",
        "Chargez partie",
        "Menu principale"
    };
    choix_pause choix = PAUSE_REPRENDRE;
    MLV_Font *police;
    int x;
    int y;
    int largeur_texte;
    int hauteur_texte;
    int i;
    int bouton_x = (LARGEUR_FENETRE - LARGEUR_BOUTON) / 2;
    int bouton_y = 205;
    int clic_valide = 0;

    police = MLV_load_font("font/The_Bomb_Sound.ttf", 28);
    while (!clic_valide) {
        MLV_clear_window(MLV_COLOR_BLACK);
        if (police != NULL) {
            MLV_get_size_of_text_with_font(
                "PAUSE", &largeur_texte, &hauteur_texte, police
            );
            MLV_draw_text_with_font(
                (LARGEUR_FENETRE - largeur_texte) / 2, 125,
                "PAUSE", police, MLV_COLOR_GOLD
            );
        } else {
            MLV_draw_text(
                LARGEUR_FENETRE / 2 - 70, 125, "PAUSE", MLV_COLOR_GOLD
            );
        }

        for (i = 0; i < 4; i++) {
            int position_y = bouton_y + i * 100;

            MLV_draw_filled_rectangle(
                bouton_x, position_y, LARGEUR_BOUTON, HAUTEUR_BOUTON,
                MLV_COLOR_FIREBRICK
            );
            if (police != NULL) {
                MLV_get_size_of_text_with_font(
                    libelles[i], &largeur_texte, &hauteur_texte, police
                );
                MLV_draw_text_with_font(
                    bouton_x + (LARGEUR_BOUTON - largeur_texte) / 2,
                    position_y + (HAUTEUR_BOUTON - hauteur_texte) / 2,
                    libelles[i], police, MLV_COLOR_WHITE
                );
            } else {
                MLV_draw_text(
                    bouton_x + 105, position_y + 25,
                    libelles[i], MLV_COLOR_WHITE
                );
            }
        }

        if (message != NULL)
            MLV_draw_text(120, 625, message, MLV_COLOR_WHITE);

        MLV_actualise_window();
        MLV_wait_mouse(&x, &y);

        for (i = 0; i < 4; i++) {
            int position_y = bouton_y + i * 100;

            if (x >= bouton_x && x <= bouton_x + LARGEUR_BOUTON &&
                y >= position_y && y <= position_y + HAUTEUR_BOUTON) {
                choix = (choix_pause)i;
                clic_valide = 1;
            }
        }
    }

    if (police != NULL)
        MLV_free_font(police);

    return choix;
}
