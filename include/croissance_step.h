//
// Created by flasque on 14/10/2026.
//

#ifndef FICHIERS_FOURNIS_CROISSANCE_STEP_H
#define FICHIERS_FOURNIS_CROISSANCE_STEP_H

#include "arbre.h"
#include "queue.h"

/* Grows a new tree with a constant light level between 0 and 1. */
void growTreeInLight(t_arbre *a, int nbSaisons, double lumiere);

// a tree that grows season by season: it keeps its queue of buds from one season to the next
typedef struct s_arbre_step
{
    t_arbre arbre;        // the tree itself (trunk, number of branches, seed)
    t_queue bourgeons;    // buds that may grow in the next season
    int saison;           // number of seasons already elapsed
} t_arbre_step;

/***
 * @brief creates a tree reduced to its trunk, whose queue of buds only contains the trunk, in season 0
 * @param x, y : tip of the trunk
 * @param seed : seed of the tree
 */
t_arbre_step createTreeStep(float x, float y, int seed);

/***
 * @brief grows the tree during ONE season, and updates the season
 * @param p_as : address of the tree (modified: branches, queue, season)
 */
void growTreeStep(t_arbre_step *p_as);

/***
 * @brief empties the queue of buds: the tree can no longer grow afterwards
 * @param p_as : address of the tree
 */
void clearBuds(t_arbre_step *p_as);

#endif //FICHIERS_FOURNIS_CROISSANCE_STEP_H
