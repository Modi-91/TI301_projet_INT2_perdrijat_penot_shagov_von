//
// Created by flasque on 14/10/2026.
//
#include <stdio.h>
#include <stdlib.h>

#include "croissance_step.h"
#include "croissance.h"
#include "croissance_lumiere.h"
#include "queue.h"

// code des fonctions exportées

void growTreeInLight(t_arbre *a, int nbSaisons, double lumiere)
{
    t_queue bourgeons = createEmptyQueue();
    enqueue(&bourgeons, a->pied);

    for (int saison = 1; saison <= nbSaisons; saison++)
    {
        t_queue suivants = createEmptyQueue();
        while (!isEmptyQueue(bourgeons))
        {
            t_rameau *b = dequeue(&bourgeons);
            if (canGrow(95))
            {
                int n = howManyBranchesInLight(lumiere);
                growBud(a, b, n, saison);
                for (int i = 0; i < b->nb_fils; i++)
                {
                    enqueue(&suivants, b->p_fils[i]);
                }
            }
            else
            {
                enqueue(&suivants, b);
            }
        }
        bourgeons = suivants;
    }

    while (!isEmptyQueue(bourgeons))
    {
        dequeue(&bourgeons);
    }
}

// étape 3 : un arbre qui pousse une saison à la fois

t_arbre_step createTreeStep(float x, float y, int seed)
{
    t_arbre_step as;

    as.arbre = createTree(x, y, seed);          // initialise aussi le générateur aléatoire
    as.bourgeons = createEmptyQueue();
    enqueue(&as.bourgeons, as.arbre.pied);
    as.saison = 0;

    return as;
}

void growTreeStep(t_arbre_step *p_as)
{
    t_queue G = createEmptyQueue();
    int saison = p_as->saison + 1;              // saison qui commence

    while (!isEmptyQueue(p_as->bourgeons))
    {
        t_rameau *b = dequeue(&p_as->bourgeons);

        if (canGrow(95))
        {
            int n = howManyBranches(70, 25);
            growBud(&p_as->arbre, b, n, saison);
            for (int k = 0; k < b->nb_fils; k++)
            {
                enqueue(&G, b->p_fils[k]);
            }
        }
        else
        {
            enqueue(&G, b);
        }
    }

    p_as->bourgeons = G;
    p_as->saison = saison;
}

void clearBuds(t_arbre_step *p_as)
{
    while (!isEmptyQueue(p_as->bourgeons))
    {
        dequeue(&p_as->bourgeons);
    }
}
