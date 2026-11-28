
#include <stdio.h>
#include "red_black_tree.h"

int main(void)
{
    tree_t *root = NULL;
    int choice;
    int item;
    int result;
    int value;
    char ch;

    while (1)
    {
        printf("\n1. Create a tree\n");
        printf("2. Display\n");
        printf("3. Search a node\n");
        printf("4. Find Maximum node in Tree\n");
        printf("5. Find Minimum node in Tree\n");
        printf("6. Deletion\n");
        printf("7. Delete Minimum node\n");
        printf("8. Delete Maximum node\n");
        printf("9. Exit\n");

        printf("Enter the choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                do
                {
                    printf("Enter the element: ");
                    scanf("%d", &item);

                    result = insert(&root, item);

                    if (result == SUCCESS)
                        printf("Insertion successful\n");
                    else
                        printf("Insertion failed\n");

                    printf("Do u want to continue (y/n): ");
                    scanf(" %c", &ch);

                } while (ch == 'y' || ch == 'Y');
                break;

            case 2:
                display(root);
                break;

            case 3:
                printf("Enter the element which you want to search: ");
                scanf("%d", &item);

                result = search(root, item);

                if (result == SUCCESS)
                    printf("Node is found\n");
                else
                    printf("Node not found\n");
                break;

            case 4:
                result = find_maximum(&root, &value);

                if (result == SUCCESS)
                    printf("Maximum node in the tree is %d\n", value);
                else
                    printf("Tree is empty\n");
                break;

            case 5:
                result = find_minimum(&root, &value);

                if (result == SUCCESS)
                    printf("Minimum node in the tree is %d\n", value);
                else
                    printf("Tree is empty\n");
                break;

           case 6:
                printf("Enter the node which you want to delete: ");
                scanf("%d", &item);

                result = delete_node(&root, item);

                if (result == SUCCESS)
                    printf("Deletion successful\n");
                else
                    printf("Node not found or deletion failed\n");
                break;

            case 7:
                result = delete_minimum(&root);

                if (result == SUCCESS)
                    printf("Minimum node deleted\n");
                else
                    printf("Tree is empty\n");
                break;

            case 8:
                result = delete_maximum(&root);

                if (result == SUCCESS)
                    printf("Maximum node deleted\n");
                else
                    printf("Tree is empty\n");
                break;

            case 9:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
