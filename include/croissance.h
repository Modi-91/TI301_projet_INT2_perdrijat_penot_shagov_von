//
// Created by flasque on 12/10/2026.
//

#ifndef FICHIERS_FOURNIS_CROISSANCE_H
#define FICHIERS_FOURNIS_CROISSANCE_H

#include "alea.h"
#include "arbre.h"

/***
 * @brief draws at random whether a bud grows or not
 * @param float : growth probability, in % (e.g. 95 in full light)
 * @return 1 if the bud grows, 0 otherwise
 */
int canGrow(float);

/***
 * @brief draws at random the number of new branches of a bud that grows
 * @param p1 : probability (in %) of getting 1 branch
 * @param p2 : probability (in %) of getting 2 branches
 * @return 1, 2 or 3 (3 with the remaining probability)
 */
int howManyBranches(float p1, float p2);

/***
 * @brief makes n branches (1 to 3) appear at the tip of bud b, in season saison
 */
void growBud(t_arbre *a, t_rameau *b, int n, int saison);

/***
 * @brief grows tree a during seasons 1 to nbSaisons
 */
void growTree(t_arbre *a, int nbSaisons);

#endif //FICHIERS_FOURNIS_CROISSANCE_H
