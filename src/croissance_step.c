//
// Created by flasque on 14/10/2026.
//
#include "croissance_step.h"
#include "croissance.h"
#include "croissance_lumiere.h"
#include "queue.h"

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
