//
// Created by flasque on 12/10/2026.
//
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "croissance.h"
#include "queue.h"

// prototypes des fonctions locales

float clampDirection(float);

// code des fonctions locales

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

// code des fonctions exportées

int canGrow(float probabilite)
{
    return (randomReal() < probabilite / 100.0);
}

void growTree(t_arbre *a, int nbSaisons)
{
    t_queue F=createEmptyQueue();
    enqueue(&F, a->pied);

    for (int i=0; i<=nbSaisons; i++)
    {
        t_queue G=createEmptyQueue();
        while (!isEmptyQueue(F))
        {
            t_rameau *b = dequeue(&F);
            if (canGrow(95))
            {
                int n = howManyBranches(70,25);
                growBud(a,b,n,nbSaisons);
                for (int i=0; i < b->nb_fils; i++)
                    enqueue(&G,b->p_fils[i]);
            }
            else
                enqueue(&G,b);
        }
        F=G;
    }
    while (!isEmptyQueue(F))
        dequeue(&F);
}