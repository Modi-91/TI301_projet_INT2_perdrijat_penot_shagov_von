/* main_etape4.c : step 4, save the trees!
   writes a tree to a file with saveTree, compares it with the provided files, then reads it back with readTree */

#include <stdio.h>
#include "arbre.h"
#include "arbres_utils.h"
#include "croissance.h"
#include "sauver_arbre.h"

/* returns 1 if both text files have the same content (Windows or Unix line endings ignored), 0 otherwise */
static int sameText(const char *nom1, const char *nom2)
{
    FILE *f1 = fopen(nom1, "rb");
    FILE *f2 = fopen(nom2, "rb");
    int c1 = 0, c2 = 0;

    if (f1 != NULL && f2 != NULL)
    {
        do
        {
            do { c1 = fgetc(f1); } while (c1 == '\r');
            do { c2 = fgetc(f2); } while (c2 == '\r');
        } while (c1 == c2 && c1 != EOF);
    }
    if (f1 != NULL) fclose(f1);
    if (f2 != NULL) fclose(f2);
    return f1 != NULL && f2 != NULL && c1 == c2;
}

int main(void)
{
    t_arbre a, b;

    // 1. seed 5, 3 seasons: the written file must be identical to data/arbre_petit.txt
    a = createTree(0, 1, 5);
    growTree(&a, 3);
    saveTree(a, "output/etape4_petit.txt");
    printf("seed 5, 3 seasons : identical to data/arbre_petit.txt ? %s\n",
           sameText("output/etape4_petit.txt", "data/arbre_petit.txt") ? "yes" : "NO");

    // 2. the written file must be readable by readTree, and give back the same tree
    b = readTree("output/etape4_petit.txt");
    printf("saved tree :\n");
    displayTree(a);
    printf("tree read back :\n");
    displayTree(b);
    printf("\n");

    // 3. seed 3, 8 seasons and seed 4, 30 seasons
    a = createTree(0, 1, 3);
    growTree(&a, 8);
    saveTree(a, "output/etape4_moyen.txt");
    printf("seed 3, 8 seasons : identical to data/arbre_moyen.txt ? %s\n",
           sameText("output/etape4_moyen.txt", "data/arbre_moyen.txt") ? "yes" : "NO");
    a = createTree(0, 1, 4);
    growTree(&a, 30);
    saveTree(a, "output/etape4_grand.txt");
    printf("seed 4, 30 seasons : identical to data/arbre_grand.txt ? %s\n",
           sameText("output/etape4_grand.txt", "data/arbre_grand.txt") ? "yes" : "NO");

    return 0;
}
