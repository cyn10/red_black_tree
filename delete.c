#include "red_black_tree.h"

static void delete_fix(tree_t **root, tree_t *node, tree_t *parent);
static void replace_node(tree_t **root, tree_t *old_node, tree_t *new_node)
{
    if (old_node->parent == NULL)
        *root = new_node;
    else if (old_node == old_node->parent->prev)
        old_node->parent->prev = new_node;
    else
        old_node->parent->next = new_node;

    if (new_node != NULL)
        new_node->parent = old_node->parent;
}



static tree_t *find_successor(tree_t *node)
{
    while (node->prev != NULL)
        node = node->prev;

    return node;
}

int delete_node(tree_t **root, int item)
{
    tree_t *node = *root;
    tree_t *replace;
    tree_t *child;
    tree_t *child_parent;
    int original_color;

    while (node != NULL && node->data != item)
    {
        if (item < node->data)
            node = node->prev;
        else
            node = node->next;
    }

    if (node == NULL)
        return FAILURE;

    replace = node;
    original_color = replace->color;

    if (node->prev == NULL)
    {
        child = node->next;
        child_parent = node->parent;
        replace_node(root, node, node->next);
    }
    else if (node->next == NULL)
    {
        child = node->prev;
        child_parent = node->parent;
        replace_node(root, node, node->prev);
    }
    else
    {
        replace = find_successor(node->next);
        original_color = replace->color;
        child = replace->next;

        if (replace->parent == node)
        {
            child_parent = replace;
            if (child != NULL)
                child->parent = replace;
        }
        else
        {
            child_parent = replace->parent;
            replace_node(root, replace, replace->next);
            replace->next = node->next;
            replace->next->parent = replace;
        }

        replace_node(root, node, replace);
        replace->prev = node->prev;
        replace->prev->parent = replace;
        replace->color = node->color;
    }

    free(node);

    if (original_color == BLACK)
        delete_fix(root, child, child_parent);

    return SUCCESS;
}



static void delete_fix(tree_t **root, tree_t *node, tree_t *parent)
{
    tree_t *sibling;

    while (node != *root &&
           (node == NULL || node->color == BLACK))
    {
        if (parent == NULL)
            break;

        if (node == parent->prev)
        {
            sibling = parent->next;

            if (sibling != NULL && sibling->color == RED)
            {
                sibling->color = BLACK;
                parent->color = RED;
                left_rotate(root, parent);
                sibling = parent->next;
            }

            if (sibling == NULL)
            {
                node = parent;
                parent = node->parent;
            }
            else if ((sibling->prev == NULL ||
                      sibling->prev->color == BLACK) &&
                     (sibling->next == NULL ||
                      sibling->next->color == BLACK))
            {
                sibling->color = RED;
                node = parent;
                parent = node->parent;
            }
            else
            {
                if (sibling->next == NULL ||
                    sibling->next->color == BLACK)
                {
                    if (sibling->prev != NULL)
                        sibling->prev->color = BLACK;

                    sibling->color = RED;
                    right_rotate(root, sibling);
                    sibling = parent->next;
                }

                sibling->color = parent->color;
                parent->color = BLACK;

                if (sibling->next != NULL)
                    sibling->next->color = BLACK;

                left_rotate(root, parent);
                node = *root;
                parent = NULL;
            }
        }
        else
        {
            sibling = parent->prev;

            if (sibling != NULL && sibling->color == RED)
            {
                sibling->color = BLACK;
                parent->color = RED;
                right_rotate(root, parent);
                sibling = parent->prev;
            }

            if (sibling == NULL)
            {
                node = parent;
                parent = node->parent;
            }
            else if ((sibling->prev == NULL ||
                      sibling->prev->color == BLACK) &&
                     (sibling->next == NULL ||
                      sibling->next->color == BLACK))
            {
                sibling->color = RED;
                node = parent;
                parent = node->parent;
            }
            else
            {
                if (sibling->prev == NULL ||
                    sibling->prev->color == BLACK)
                {
                    if (sibling->next != NULL)
                        sibling->next->color = BLACK;

                    sibling->color = RED;
                    left_rotate(root, sibling);
                    sibling = parent->prev;
                }

                sibling->color = parent->color;
                parent->color = BLACK;

                if (sibling->prev != NULL)
                    sibling->prev->color = BLACK;

                right_rotate(root, parent);
                node = *root;
                parent = NULL;
            }
        }
    }

    if (node != NULL)
        node->color = BLACK;
}


int delete_minimum(tree_t **root)
{
    tree_t *temp = *root;

    if (temp == NULL)
        return FAILURE;

    while (temp->prev != NULL)
        temp = temp->prev;

    return delete_node(root, temp->data);
}



int delete_maximum(tree_t **root)
{
    tree_t *temp = *root;

    if (temp == NULL)
        return FAILURE;

    while (temp->next != NULL)
        temp = temp->next;

    return delete_node(root, temp->data);
}
