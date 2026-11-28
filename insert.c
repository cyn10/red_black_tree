#include <stdlib.h>
#include "red_black_tree.h"

static tree_t *create_node(int item);
static void insert_fix(tree_t **root, tree_t *node);


static tree_t *create_node(int item)
{
    tree_t *new = malloc(sizeof(tree_t));

    if (new == NULL)
        return NULL;

    new->data = item;
    new->color = RED;
    new->prev = NULL;
    new->next = NULL;
    new->parent = NULL;

    return new;
}



int insert(tree_t **root, int item)
{
    tree_t *new = create_node(item);
    
    if (new == NULL)
        return FAILURE;

    if (*root == NULL)
    {
        *root = new;
        new->color = BLACK;
        return SUCCESS;
    }

    tree_t *temp = *root;
    tree_t *prev = NULL;


    while (temp != NULL)
    {
        prev = temp;

        if (item < temp->data)
            temp = temp->prev;
        else if (item > temp->data)
            temp = temp->next;
        else
        {
            free(new);
            return FAILURE;
        }
    }

    new->parent = prev;

    if (item < prev->data)
        prev->prev = new;
    else
        prev->next = new;

    insert_fix(root, new);

    return SUCCESS;
}


static void insert_fix(tree_t **root, tree_t *node)
{
    tree_t *parent;
    tree_t *grandparent;
    tree_t *uncle;

    while (node != *root && node->parent->color == RED)
    {
        parent = node->parent;
        grandparent = parent->parent;

        if (parent == grandparent->prev)
        {
            uncle = grandparent->next;

            if (uncle != NULL && uncle->color == RED)
            {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                node = grandparent;
            }
            else
            {
                if (node == parent->next)
                {
                    node = parent;
                    left_rotate(root, node);
                    parent = node->parent;
                    grandparent = parent->parent;
                }

                parent->color = BLACK;
                grandparent->color = RED;
                right_rotate(root, grandparent);
            }
        }
        else
        {
            uncle = grandparent->prev;

            if (uncle != NULL && uncle->color == RED)
            {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                node = grandparent;
            }
            else
            {
                if (node == parent->prev)
                {
                    node = parent;
                    right_rotate(root, node);
                    parent = node->parent;
                    grandparent = parent->parent;
                }

                parent->color = BLACK;
                grandparent->color = RED;
                left_rotate(root, grandparent);
            }
        }
    }

    (*root)->color = BLACK;
}
