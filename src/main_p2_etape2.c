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
        printf("Light %.2f (%d trials) - 1 branch %d, 2 branches %d, 3 branches %d\n",
               niveaux[niveau], tirages, compte[1], compte[2], compte[3]);
    }

    return 0;
}
