#include "red_black_tree.h"

int search(tree_t *root, int item)
{
    while (root != NULL)
    {
        if (item == root->data)
            return SUCCESS;
        else if (item < root->data)
            root = root->prev;
        else
            root = root->next;
    }

    return FAILURE;
}

int find_minimum(tree_t **root, int *min)
{
    tree_t *temp = *root;

    if (temp == NULL)
        return FAILURE;

    while (temp->prev != NULL)
        temp = temp->prev;

    *min = temp->data;

    return SUCCESS;
}

int find_maximum(tree_t **root, int *max)
{
    tree_t *temp = *root;

    if (temp == NULL)
        return FAILURE;

    while (temp->next != NULL)
        temp = temp->next;

    *max = temp->data;

    return SUCCESS;
}
