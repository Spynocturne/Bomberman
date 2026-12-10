#ifndef CONTROLS_H
#define CONTROLS_H

/**
 * @file controls.h
 * @brief Traduction des evenements MLV en actions de jeu.
 */

#include <MLV/MLV_all.h>

/** @brief Actions clavier et souris reconnues par le jeu. */
typedef enum {
    NONE,               /**< Aucune action reconnue. */
    UP,                 /**< Deplacement vers le haut. */
    DOWN,               /**< Deplacement vers le bas. */
    RIGHT,              /**< Deplacement vers la droite. */
    LEFT,               /**< Deplacement vers la gauche. */
    SPACE,              /**< Pose d'une bombe ou validation. */
    B,                  /**< Pose d'une bombe puissante. */
    N,                  /**< Pose d'une bombe carree. */
    ESCAPE,             /**< Mise en pause. */
    MOUSE_LEFT_CLICK,   /**< Clic gauche de souris. */
    P2_UP,              /**< Deplacement haut associe a Z. */
    P2_DOWN,            /**< Deplacement bas associe a S. */
    P2_RIGHT,           /**< Deplacement droite associe a D. */
    P2_LEFT             /**< Deplacement gauche associe a Q. */
} ToucheClavier;


/** @brief Recupere la touche et l'etat d'un evenement MLV.
 *  @param state Pointeur recevant l'etat du bouton clavier.
 *  @return Touche clavier associee a l'evenement.
 */
MLV_Keyboard_button get_key_pressed(MLV_Button_state *state);

/** @brief Convertit une touche en action du joueur principal.
 *  @param key Touche MLV a convertir.
 *  @return Action correspondante, ou NONE si elle n'est pas geree.
 */
ToucheClavier convert_key_to_enum(MLV_Keyboard_button key);

/** @brief Convertit une touche ZQSD en action du second joueur.
 *  @param key Touche MLV a convertir.
 *  @return Action correspondante, ou NONE si elle n'est pas geree.
 */
ToucheClavier convert_key_to_enum_p2(MLV_Keyboard_button key);

/** @brief Lit un evenement clavier et renseigne les actions des deux joueurs.
 *  @param p1_key Action du joueur principal.
 *  @param p2_key Action du second joueur.
 *  @param state Etat du bouton clavier.
 */
void get_event_one_player(ToucheClavier *p1_key, ToucheClavier *p2_key,MLV_Button_state *state);

/** @brief Recupere une action clavier ou un clic gauche.
 *  @return Action correspondant a l'evenement, ou NONE.
 */
ToucheClavier get_event();

/** @brief Vide la file des evenements MLV en attente. */
void clear_event();


#endif