#ifndef RED_BLACK_TREE_H
#define RED_BLACK_TREE_H

#include <stdio.h>
#include<stdlib.h>
#define RED   0
#define BLACK 1

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    int data;
    int color;
    struct node *prev;
    struct node *next;
    struct node *parent;
} tree_t;

int insert(tree_t **root, int item);
void display(tree_t *root);
int search(tree_t *root, int item);
int find_minimum(tree_t **root, int *min);
int find_maximum(tree_t **root, int *max);
void left_rotate(tree_t **root, tree_t *node);
void right_rotate(tree_t **root, tree_t *node);
int delete_node(tree_t **root, int item);
int delete_minimum(tree_t **root);
int delete_maximum(tree_t **root);

#endif
