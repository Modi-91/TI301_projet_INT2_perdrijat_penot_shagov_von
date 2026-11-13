#include <stdio.h>

#include "croissance_lumiere.h"

int main(void)
{
    const double niveaux[] = {0.39, 0.40, 0.70};
    const int tirages = 100000;

    for (size_t niveau = 0; niveau < sizeof niveaux / sizeof niveaux[0]; niveau++)
    {
        int compte[4] = {0};
        for (int i = 0; i < tirages; i++)
        {
            compte[howManyBranchesInLight(niveaux[niveau])]++;
        }
        printf("Lumiere %.2f (%d essais) - 1 rameau %d, 2 rameaux %d, 3 rameaux %d\n",
               niveaux[niveau], tirages, compte[1], compte[2], compte[3]);
    }

    return 0;
}
