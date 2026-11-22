//
// Created by flasque on 14/10/2026.
//

#include "sauver_arbre.h"
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

// étape 4 : sauvegarde de l'arbre a dans le fichier texte nom_fichier
// la sauvegarde doit être effectuée par un PARCOURS EN LARGEUR de l'arbre (file de rameaux, voir queue.h) :
// c'est l'ordre que readTree attend pour relire le fichier
void saveTree(t_arbre a, char *nom_fichier)
{
    // ouverture du fichier en écriture, en mode texte (fourni, à ne pas modifier)
    FILE *f = fopen(nom_fichier, "wt");
    if (f == NULL)
    {
        perror("Impossible de creer le fichier");
        return;
    }

    // première ligne : extrémité du pied
    fprintf(f, "%.2f %.2f\n", a.pied->x, a.pied->y);

    // parcours en largeur : un rameau ne connaît pas son père,
    // on écrit donc la ligne de chaque fils quand on traite son père
    t_queue file = createEmptyQueue();
    enqueue(&file, a.pied);
    while (!isEmptyQueue(file))
    {
        t_rameau *pere = dequeue(&file);
        for (int i = 0; i < pere->nb_fils; i++)
        {
            t_rameau *fils = pere->p_fils[i];
            fprintf(f, "%d %d %d %.2f %.2f %d %d\n",
                    fils->num, fils->saison, pere->num, fils->dir,
                    fils->longueur, fils->gen, (int) fils->etat);
            enqueue(&file, fils);
        }
    }
    // la file est vide : rien d'autre à libérer

    // fermeture du fichier (fourni, à ne pas modifier)
    fclose(f);
}
