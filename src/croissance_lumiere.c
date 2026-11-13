#include <stddef.h>

#include "alea.h"
#include "croissance_lumiere.h"

typedef struct
{
    int valeur;
    double probabilite;
} t_entree_tirage;

static const t_entree_tirage pleine_lumiere[] = {
    {1, 0.70},
    {2, 0.25},
    {3, 0.05}
};

static const t_entree_tirage lumiere_moyenne[] = {
    {1, 0.85},
    {2, 0.15}
};

static int drawFromTable(const t_entree_tirage table[], size_t taille)
{
    double tirage = randomReal();
    double cumul = 0.0;

    for (size_t i = 0; i + 1 < taille; i++)
    {
        cumul += table[i].probabilite;
        if (tirage < cumul)
        {
            return table[i].valeur;
        }
    }

    return table[taille - 1].valeur;
}

int howManyBranchesInLight(double lumiere)
{
    if (lumiere >= 0.7)
    {
        return drawFromTable(pleine_lumiere, sizeof pleine_lumiere / sizeof pleine_lumiere[0]);
    }
    if (lumiere >= 0.4)
    {
        return drawFromTable(lumiere_moyenne, sizeof lumiere_moyenne / sizeof lumiere_moyenne[0]);
    }

    return 1;
}
