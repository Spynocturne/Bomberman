
#include <stdio.h>
#include <time.h>

void display_time(void)
{
    static clock_t start_time = 0;
    static clock_t last_time = 0;
    clock_t current_time;

    if (start_time == 0)
        start_time = clock();

    current_time = clock();

    if (current_time - last_time >= CLOCKS_PER_SEC / 2)
    {
        printf("Temps : %.2f secondes\n",
            (double)(current_time - start_time) / CLOCKS_PER_SEC);
        last_time = current_time;
    }
}

int main(void)
{
    while (1)
        display_time();

    return (0);
}

/*
2. Explication

    clock() récupère le temps CPU utilisé par ton programme.

    CLOCKS_PER_SEC représente le nombre de ticks par seconde.

    CLOCKS_PER_SEC / 2 représente donc 0,5 seconde.

    static clock_t last_time conserve la valeur entre les appels à la fonction.

La fonction vérifie à chaque passage si 0,5 seconde s'est écoulée.
3. Attention à une subtilité importante !

clock() mesure le temps CPU consommé par ton programme, et non le temps réel écoulé.

Pour un Bomberman, je te conseille plutôt gettimeofday() sous Linux, qui permet de mesurer le temps réel et fonctionne avec tes options de compilation C89.

C'est beaucoup plus adapté pour :

    Faire exploser une bombe après 3 secondes.

    Faire disparaître une explosion après 0,5 seconde.

    Gérer un chronomètre de partie.

Mon conseil : utilise gettimeofday() pour ton Bomberman si tu travailles sous Linux. C'est une meilleure base pour gérer les événements temporels du jeu.

*/