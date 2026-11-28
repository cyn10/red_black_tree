
#include "red_black_tree.h"

void left_rotate(tree_t **root, tree_t *node)
{
    tree_t *temp = node->next;

    node->next = temp->prev;

    if (temp->prev != NULL)
        temp->prev->parent = node;

    temp->parent = node->parent;

    if (node->parent == NULL)
        *root = temp;
    else if (node == node->parent->prev)
        node->parent->prev = temp;
    else
        node->parent->next = temp;

    temp->prev = node;
    node->parent = temp;
}

void right_rotate(tree_t **root, tree_t *node)
{
    tree_t *temp = node->prev;

    node->prev = temp->next;

    if (temp->next != NULL)
        temp->next->parent = node;

    temp->parent = node->parent;

    if (node->parent == NULL)
        *root = temp;
    else if (node == node->parent->next)
        node->parent->next = temp;
    else
        node->parent->prev = temp;

    temp->next = node;
    node->parent = temp;
}
