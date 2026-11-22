//
// Created by flasque on 14/10/2026.
//
/* main_etape1.c : step 1, getting started with the environment
   read a tree, display it, draw it and animate its growth */

#include <stdio.h>
#include "arbre.h"
#include "arbres_utils.h"
#include "dessin.h"

int main(void)
{
    t_arbre a;

    // read the tree described in a text file
    a = readTree("data/exemple1.txt");

    // print all its branches in the console
    displayTree(a);

    // side view drawing, to open in a web browser
    drawSvg(a.pied, "output/exemple1.svg");

    // animation of the growth, season by season (0.5 s per season)
    animateSvg(a.pied, "output/exemple1_animation.svg", 0.5);

    // three interactive views: tree data structures and branching tree
    drawHtml(a.pied, "output/exemple1.html");

    return 0;
}
