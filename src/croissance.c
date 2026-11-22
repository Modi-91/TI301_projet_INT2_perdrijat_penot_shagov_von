//
// Created by flasque on 12/10/2026.
//
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "croissance.h"
#include "queue.h"

// prototypes of local functions

float clampDirection(float);

// code of local functions

float clampDirection(float dir)
{
    float res = dir;

    if (res < -80)
    {
        res = -80;
    }
    else if (res > 80)
    {
        res = 80;
    }

    return res;
}

// code of exported functions

int canGrow(float probabilite)
{
    return randomReal() < probabilite / 100.0;
}

void growBud(t_arbre *a, t_rameau *b, int n, int saison)
{
    // array of children: growBranch does not fill it, we have to do it ourselves
    b->p_fils = malloc(n * sizeof(t_rameau *));
    if (b->p_fils == NULL)
    {
        printf("Allocation error in growBud\n");
        exit(EXIT_FAILURE);
    }
    b->nb_fils = n;

    for (int i = 0; i < n; i++)
    {
        float dir;
        float longueur;

        // each draw in its own statement: the order must be the one given in the subject
        if (i == 0)
        {
            // first branch: extends its parent
            dir = b->dir + (float) randomBetween(-10, 10);
        }
        else
        {
            // next branches: side, then angle
            int cote = randomInt(2);                      // 0: left, 1: right
            float angle = (float) randomBetween(30, 60);
            dir = (cote == 0) ? b->dir - angle : b->dir + angle;
        }
        longueur = (float) randomBetween(0.7, 1.3);       // always last

        dir = clampDirection(dir);                        // just before growBranch
        b->p_fils[i] = growBranch(a, b, saison, dir, longueur);
    }
}

int howManyBranches(float proba1, float proba2)
{
    // a single draw: otherwise the sequence of random numbers is shifted
    float tirage = randomReal() * 100.0f;

    if (tirage < proba1)
    {
        return 1;
    }
    else if (tirage < proba1 + proba2)
    {
        return 2;
    }
    else
    {
        return 3;
    }
}

void growTree(t_arbre *a, int nbSaisons)
{
    t_queue F=createEmptyQueue();     // buds of the current season
    enqueue(&F, a->pied);

    for (int saison = 1; saison <= nbSaisons; saison++)
    {
        t_queue G=createEmptyQueue(); // buds of the next season
        while (!isEmptyQueue(F))
        {
            t_rameau *b = dequeue(&F);
            if (canGrow(95))
            {
                int n = howManyBranches(70,25);
                growBud(a,b,n,saison);
                for (int i=0; i < b->nb_fils; i++)
                    enqueue(&G,b->p_fils[i]);
            }
            else
                enqueue(&G,b);        // it will try again next season
        }
        F=G;
    }
    // after the last season: empty F
    while (!isEmptyQueue(F))
        dequeue(&F);
}
