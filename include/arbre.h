/**
 * @file arbre.h
 * @brief Structures and construction of a tree (provided module).
 *
 * A tree is made of branches. Each branch is a segment that starts from the
 * tip of its parent, and we store its tip (x ; y).
 * A branch has at most NB_FILS_MAX children. The first branch, the trunk, starts from the ground.
 */
#ifndef ARBRE_H
#define ARBRE_H

/** @brief Approximate value of pi, to convert degrees to radians. */
#define PI 3.14159265358979

/** @brief Possible states of a branch (field t_rameau::etat). */
typedef enum e_type
{
    BOURGEON = 0,   /**< bud: branch without children, which can still grow */
    BOIS = 1        /**< wood: branch that has produced at least one child */
} t_type;

/**
 * @brief A branch of the tree (node of the tree).
 */
typedef struct s_rameau
{
    int num;                   /**< branch number (order of appearance, 0 for the trunk) */

    float longueur;           /**< length of the branch */
    float x;                   /**< tip of the branch: horizontal position */
    float y;                   /**< tip of the branch: altitude */
    float dir;                 /**< direction in degrees (0 = vertical, positive to the right) */

    int saison;              /**< season of appearance */
    int gen;                 /**< generation (depth in the tree, 0 for the trunk) */
    t_type etat;              /**< BOURGEON (bud) or BOIS (wood) */

    unsigned char nb_fils;     /**< number of children, from 0 to NB_FILS_MAX */
    struct s_rameau **p_fils;    /**< branches grown from its tip: dynamic array of nb_fils cells (NULL if no children) */
} t_rameau;

/** @brief Maximum number of children of a branch. */
#define NB_FILS_MAX 3

/**
 * @brief A tree: its trunk, its number of branches and its seed.
 */
typedef struct
{
    t_rameau *pied;              /**< first branch: the root of the tree */
    int nb_rameaux;            /**< number of branches of the tree */
    int seed;                  /**< seed of the random number generator used to grow the tree */
} t_arbre;

/**
 * @brief Creates a branch (bud, without children).
 *
 * The branch is allocated dynamically; its array of children is empty (p_fils is NULL).
 * The program stops if the allocation fails.
 *
 * @param x        horizontal position of the tip
 * @param y        altitude of the tip
 * @param dir      direction in degrees (0 = vertical)
 * @param longueur length of the branch
 * @param saison   season of appearance
 * @param gen      generation (depth in the tree)
 * @param num      branch number
 * @return the address of the created branch
 */
t_rameau *createBranch(float x, float y, float dir, float longueur, int saison, int gen, int num);

/**
 * @brief Creates a tree containing only its trunk.
 *
 * The trunk is a vertical bud with number 0, generation 0, appeared in season 0.
 * It starts from the ground, at point (x ; 0): its length is therefore y.
 * The seed is stored in the tree, and the random number generator is initialised
 * with it (randomInit): grow the tree right after creating it.
 * The program stops if an allocation fails.
 *
 * @param x    horizontal position of the tip of the trunk
 * @param y    altitude of the tip of the trunk
 * @param seed seed of the random number generator
 * @return the created tree
 */
t_arbre createTree(float x, float y, int seed);

/**
 * @brief Creates a new branch that grows from the tip of an existing branch.
 *
 * The tip of the new branch is computed from the tip of the parent,
 * the direction and the length. The new branch is a bud of generation
 * parent->gen + 1, which receives the number a->nb_rameaux (the number of branches
 * of the tree increases by 1). The parent is set to the BOIS (wood) state.
 *
 * The new branch is not stored in the p_fils array of the parent: it is up to the caller
 * to allocate this array (it knows the number of children), to put the branch in it and
 * to update parent->nb_fils.
 *
 * @param a        tree the parent belongs to (modified)
 * @param parent   branch from whose tip the new branch grows
 * @param saison   season of appearance of the new branch
 * @param dir      direction of the new branch, in degrees (0 = vertical)
 * @param longueur length of the new branch
 * @return the address of the new branch
 */
t_rameau *growBranch(t_arbre *a, t_rameau *parent, int saison, float dir, float longueur);

#endif
