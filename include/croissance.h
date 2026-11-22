//
// Created by flasque on 12/10/2026.
//

#ifndef FICHIERS_FOURNIS_CROISSANCE_H
#define FICHIERS_FOURNIS_CROISSANCE_H

#include "alea.h"
#include "arbre.h"

/***
 * @brief tire au hasard si un bourgeon pousse ou non
 * @param float : probabilité de pousse, en % (ex : 95 en pleine lumière)
 * @return 1 si le bourgeon pousse, 0 sinon
 */
int canGrow(float);

/***
 * @brief tire au hasard le nombre de nouveaux rameaux d'un bourgeon qui pousse
 * @param p1 : probabilité (en %) d'obtenir 1 rameau
 * @param p2 : probabilité (en %) d'obtenir 2 rameaux
 * @return 1, 2 ou 3 (3 avec la probabilité restante)
 */
int howManyBranches(float p1, float p2);

/***
 * @brief fait apparaître n rameaux (1 à 3) à l'extrémité du bourgeon b, à la saison saison
 */
void growBud(t_arbre *a, t_rameau *b, int n, int saison);

/***
 * @brief fait pousser l'arbre a pendant les saisons 1 à nbSaisons
 */
void growTree(t_arbre *a, int nbSaisons);

#endif //FICHIERS_FOURNIS_CROISSANCE_H
