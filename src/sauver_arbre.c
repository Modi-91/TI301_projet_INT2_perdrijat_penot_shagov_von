//
// Created by flasque on 14/10/2026.
//

#include "sauver_arbre.h"
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

// step 4: saves tree a to the text file nom_fichier
// the save must be performed by a BREADTH-FIRST TRAVERSAL of the tree (queue of branches, see queue.h):
// this is the order readTree expects to read the file back
void saveTree(t_arbre a, char *nom_fichier)
{
    // open the file for writing, in text mode (provided, do not modify)
    FILE *f = fopen(nom_fichier, "wt");
    if (f == NULL)
    {
        perror("Cannot create the file");
        return;
    }

    // first line: tip of the trunk
    fprintf(f, "%.2f %.2f\n", a.pied->x, a.pied->y);

    // breadth-first traversal: a branch does not know its parent,
    // so we write the line of each child when we process its parent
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
    // the queue is empty: nothing else to free

    // close the file (provided, do not modify)
    fclose(f);
}
