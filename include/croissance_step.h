//
// Created by flasque on 14/10/2026.
//

#ifndef FICHIERS_FOURNIS_CROISSANCE_STEP_H
#define FICHIERS_FOURNIS_CROISSANCE_STEP_H

#include "arbre.h"

/* Fait pousser un arbre neuf avec une lumière constante entre 0 et 1. */
void growTreeInLight(t_arbre *a, int nbSaisons, double lumiere);

#include "arbre.h"
#include "queue.h"

// un arbre qui pousse saison par saison : il garde sa file de bourgeons d'une saison à l'autre
typedef struct s_arbre_step
{
    t_arbre arbre;        // l'arbre lui-même (pied, nombre de rameaux, graine)
    t_queue bourgeons;    // bourgeons qui pourront pousser à la saison suivante
    int saison;           // nombre de saisons déjà écoulées
} t_arbre_step;

/***
 * @brief crée un arbre réduit à son pied, dont la file de bourgeons ne contient que le pied, à la saison 0
 * @param x, y : extrémité du pied
 * @param seed : graine de l'arbre
 */
t_arbre_step createTreeStep(float x, float y, int seed);

/***
 * @brief fait pousser l'arbre pendant UNE saison, et met à jour la saison
 * @param p_as : adresse de l'arbre (modifié : rameaux, file, saison)
 */
void growTreeStep(t_arbre_step *p_as);

/***
 * @brief vide la file de bourgeons : l'arbre ne peut plus pousser ensuite
 * @param p_as : adresse de l'arbre
 */
void clearBuds(t_arbre_step *p_as);

#endif //FICHIERS_FOURNIS_CROISSANCE_STEP_H
