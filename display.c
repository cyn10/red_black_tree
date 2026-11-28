#include <stdio.h>
#include "red_black_tree.h"

void display(tree_t *root)
{
    if (root == NULL)
        return;

    display(root->prev);

    if (root->color == RED)
        printf("(%d)--(RED->%d)\n", root->data, root->color);
    else
        printf("(%d)--(BLACK->%d)\n", root->data, root->color);

    display(root->next);
}