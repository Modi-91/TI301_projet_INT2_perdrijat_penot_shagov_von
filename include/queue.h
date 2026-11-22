//
// Created by flasque on 13/10/2026.
//

#ifndef FICHIERS_FOURNIS_QUEUE_H
#define FICHIERS_FOURNIS_QUEUE_H

#include "arbre.h"

struct s_qcell
{
    t_rameau *data;
    struct s_qcell *next;
};

typedef struct s_qcell t_qcell;

typedef struct s_queue
{
    t_qcell *head;
    t_qcell *tail;
} t_queue;

/***
 * @brief creates an empty queue
 * @return a queue whose head and tail are NULL
 */
t_queue createEmptyQueue(void);

/***
 * @brief tests whether a queue is empty
 * @param t_queue : queue to test
 * @return 1 if the queue is empty, 0 otherwise
 */
int isEmptyQueue(t_queue);

/***
 * @brief adds a branch at the end of the queue (tail side)
 * @param t_queue * : address of the queue to modify
 * @param t_rameau * : address of the branch to enqueue
 * @return : void
 */
void enqueue(t_queue *, t_rameau *);

/***
 * @brief removes the branch at the front of the queue (head side)
 * @param t_queue * : address of the queue to modify
 * @return the address of the removed branch, NULL if the queue is empty
 */
t_rameau *dequeue(t_queue *);

/***
 * @brief prints the numbers of the branches in the queue, from the exit (head) to the entrance (tail)
 * @param t_queue : queue to display
 * @return : void
 */
void displayQueue(t_queue);

#endif //FICHIERS_FOURNIS_QUEUE_H
