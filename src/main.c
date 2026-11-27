#include <MLV/MLV_all.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/affichage_grille.h"
#include "../include/menu.h"

int main(){
    Grid grille;
    Assets_Grille assets = {NULL, NULL, NULL};
    int choix;
    int quitter = 0; /* par defaut on ne quitte pas le jeu */

    /* cree la fenetre */
    MLV_create_window("Bomberman", "Test affichage grille", 760, 760);

    /* menu */

    while (quitter != 1){
        choix = afficher_menu();
        if (choix == MENU_NOUVELLE_PARTIE) {

            init_grid(&grille, 1);

            charger_assets_grille(&assets);

            afficher_grille(grille, assets);

            MLV_actualise_window();

            MLV_wait_mouse(NULL, NULL);

            liberer_assets_grille(&assets);
        }

        else if (choix == MENU_MEILLEURS_SCORES) {
            /* Rien pour le moment */
        }

        else if (choix == MENU_CHARGER_PARTIE) {
            /* A faire plus tard */
        }

        else if (choix == MENU_QUITTER) {
            quitter = 1;
        }
    }

    MLV_free_window();
    exit(EXIT_SUCCESS);
}