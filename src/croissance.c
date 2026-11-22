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
    return randomReal() < probabilite / 100.0;
}

void growBud(t_arbre *a, t_rameau *b, int n, int saison)
{
    // tableau des enfants : growBranch ne le remplit pas, c'est à nous de le faire
    b->p_fils = malloc(n * sizeof(t_rameau *));
    if (b->p_fils == NULL)
    {
        printf("Erreur d'allocation dans growBud\n");
        exit(EXIT_FAILURE);
    }
    b->nb_fils = n;

    for (int i = 0; i < n; i++)
    {
        float dir;
        float longueur;

        // chaque tirage dans sa propre instruction : l'ordre doit être celui du sujet
        if (i == 0)
        {
            // première branche : prolonge le parent
            dir = b->dir + (float) randomBetween(-10, 10);
        }
        else
        {
            // branches suivantes : côté, puis angle
            int cote = randomInt(2);                      // 0 : gauche, 1 : droite
            float angle = (float) randomBetween(30, 60);
            dir = (cote == 0) ? b->dir - angle : b->dir + angle;
        }
        longueur = (float) randomBetween(0.7, 1.3);       // toujours en dernier

        dir = clampDirection(dir);                        // juste avant growBranch
        b->p_fils[i] = growBranch(a, b, saison, dir, longueur);
    }
}

int howManyBranches(float proba1, float proba2)
{
    // un seul tirage : sinon la suite des nombres aléatoires est décalée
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
    t_queue F=createEmptyQueue();
    enqueue(&F, a->pied);

    for (int saison = 1; saison <= nbSaisons; saison++)
    {
        t_queue G=createEmptyQueue();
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
                enqueue(&G,b);
        }
        F=G;
    }
    while (!isEmptyQueue(F))
        dequeue(&F);
}