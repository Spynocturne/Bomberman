#include "../include/ancien_mov.h"

/**
 * @file ancien_mov.c
 * @brief Ancien prototype de conversion des touches en mouvements.
 *
 * Ce fichier n'est pas utilise par la compilation principale et contient
 * une implementation historique incomplete.
 */

/**
 * @brief Ancien essai de conversion d'une touche en deplacement.
 * @param t Touche clavier examinee.
 * @param x Coordonnees horizontales fournies a l'ancien prototype.
 * @param y Coordonnees verticales fournies a l'ancien prototype.
 * @return Indicateur defini par cette ancienne implementation.
 * @warning Cette routine est obsolete et son implementation est incomplete.
 */
int clavier (MLV_Keyboard_button t, position *x, position *y){
    &x = 0; /*faut mettre la position du jouer*/
    &y = 0;
    int res = 0;
    if((t==MLV_Keyboard_UP || t==MLV_Keyboard_z) && &y >=0){ 
        &y = &y -1;
        res = 1;
    }
    if((t==MLV_Keyboard_DOWN || t==MLV_Keyboard_button_s) && &y >= 0){
        &y = &y +1;
        res = 1;
    }
    if((t==MLV_Keyboard_RIGHT || t==MLV_Keyboard_button_d) && &x >= 0){
        &x = &x +1;
        res=1;
    }
    if((t==MLV_Keyboard_LEFT || t==MLV_Keyboard_q) && &x >= 0){
        &x = &x -1;
        res = 1;
    }
    /* if(t==MLV_Keyboard_SPACE){
       "placer la bomber"
    }
    */
    return res;
}

/**
 * @brief Ancien point d'entree de calcul d'un mouvement.
 * @param x Position horizontale historique.
 * @param y Position verticale historique.
 * @warning Le corps de cette fonction est vide; elle n'est pas utilisee.
 */
position mouvement(position*x, position*y){

}