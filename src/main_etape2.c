//
// Created by flasque on 15/10/2026.
//
/* main_etape2.c : step 2, growing a tree in full light
   tests the growth functions, one by one, in the order of the subject */

#include <stdio.h>
#include "arbre.h"
#include "arbres_utils.h"
#include "dessin.h"
#include "alea.h"
#include "queue.h"
#include "croissance.h"
#include "croissance_step.h"

int main(void)
{
    int compte[4] = {0, 0, 0, 0};
    t_arbre a, b, c;
    t_queue q;

    // 1. howManyBranches: 1,000,000 draws (default seed of the generator)
    for (int i = 0; i < 1000000; i++)
    {
        compte[howManyBranches(70, 25)]++;
    }
    printf("howManyBranches(70, 25) : 1 -> %d times, 2 -> %d times, 3 -> %d times\n", compte[1], compte[2], compte[3]);
    printf("expected, within 2000   : 1 -> 700000 times, 2 -> 250000 times, 3 -> 50000 times\n\n");

    // 2. growBud: the trunk of a tree produces 3 branches in season 1
    a = createTree(0, 1, 1);
    growBud(&a, a.pied, 3, 1);
    displayTree(a);
    printf("\n");

    // 3. the queue: enqueue the 3 children of the trunk, then dequeue them
    q = createEmptyQueue();
    for (int i = 0; i < a.pied->nb_fils; i++)
    {
        enqueue(&q, a.pied->p_fils[i]);
    }
    displayQueue(q);
    if (!isEmptyQueue(q))
    {
        printf("dequeued : branch %d\n", dequeue(&q)->num);
        displayQueue(q);
    }
    while (!isEmptyQueue(q))
    {
        dequeue(&q);
    }
    displayQueue(q);
    printf("\n");

    // 4. growTree: with seed 5 and 3 seasons, we must obtain arbre_petit.txt
    b = createTree(0, 1, 5);
    growTree(&b, 3);
    printf("growTree, seed 5, 3 seasons :\n");
    displayTree(b);
    printf("arbre_petit.txt :\n");
    displayTree(readTree("data/arbre_petit.txt"));
    printf("\n");

    // 5. drawing and animation: with seed 3 and 8 seasons, to compare with data/animation_8_saisons.svg
    c = createTree(0, 1, 3);
    growTree(&c, 8);
    printf("growTree, seed 3, 8 seasons : %d branches (arbre_moyen.txt : 38 branches)\n", c.nb_rameaux);
    drawSvg(c.pied, "output/etape2_moyen.svg");
    animateSvg(c.pied, "output/etape2_moyen_animation.svg", 0.6);

    // question: why are the first 8 seasons of animation_8_saisons.svg and animation_15_saisons.svg identical?
    // answer: both trees have the same seed (3). createTree initialises the generator with this seed,
    // so the sequence of random numbers is exactly the same. During seasons 1 to 8, both simulations
    // make the same draws, in the same order (same buds, same queue): they build the same tree.
    // The 15-season simulation simply continues after season 8 with the next draws of the sequence.
    c = createTree(0, 1, 3);
    growTree(&c, 15);
    animateSvg(c.pied, "output/etape2_15_saisons_animation.svg", 0.6);

    // 6. step 3: growTree and 8 calls to growTreeStep must give the same tree
    t_arbre d = createTree(0, 1, 3);
    growTree(&d, 8);
    t_arbre_step e = createTreeStep(0, 1, 3);
    for (int s = 0; s < 8; s++)
    {
        growTreeStep(&e);
    }
    clearBuds(&e);
    printf("\nstep 3 : growTree -> %d branches, 8 x growTreeStep -> %d branches (season %d)\n",
           d.nb_rameaux, e.arbre.nb_rameaux, e.saison);
    displayTree(e.arbre);

    return 0;
}
