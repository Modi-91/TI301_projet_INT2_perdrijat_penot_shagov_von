/* main.c : votre programme principal */

#include <stdio.h>
#include "arbre.h"
#include "dessin.h"
#include "arbres_utils.h"
#include "alea.h"
#include "croissance.h"
#include "croissance_step.h"
#include "sauver_arbre.h"

int main(void)
{
    int nbSaisons = 8;
    double lumiere = 0.6;
    t_arbre arbre = createTree(0, 1, 3);

    growTreeInLight(&arbre, nbSaisons, lumiere);
    printf("%d rameaux apres %d saisons avec une lumiere de %.2f\n",
           arbre.nb_rameaux, nbSaisons, lumiere);

    saveTree(arbre, "output/foret.txt");
    drawSvg(arbre.pied, "output/foret.svg");
    animateSvg(arbre.pied, "output/foret_animation.svg", 0.6);

    return 0;
}
