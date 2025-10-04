#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *pre, *next;
} Node;

void append(Node **r, int data)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;

    if ((*r) == NULL)
    {
        (*r) = newNode;
        newNode->next = newNode->pre = (*r);
    }
    else
    {
        Node *temp = (*r)->pre;

        newNode->next = (*r);
        newNode->pre = temp;
        temp->next = newNode;
        (*r)->pre = newNode;
    }
}

void display(Node *r)
{
    Node *temp = r;
    if (r == NULL)
        return;

    while (temp->next != r)
    {
        printf("\n %d", temp->data);
        temp = temp->next;
    }

    printf("\n %d", temp->data);
}

void insertFirst(Node **r, int data)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;

    if ((*r) == NULL)
    {
        (*r) = newNode;
        newNode->pre = newNode->next = (*r);
    }
    else
    {
        (*r)->pre->next = newNode;
        newNode->pre = (*r)->pre;
        newNode->next = (*r);
        (*r)->pre = newNode;
        (*r) = newNode;
    }
}

int search(Node *head, int data)
{
    int index = 0;
    Node *temp = head->next;
    while (temp != head)
    {
        index++;
        if (temp->data == data)
        {
            // printf("%d",index);
            return index;
        }
        temp = temp->next;
    }

    return (temp->data == data) ? index++ : -1;
}
int count(Node *head)
{
    int index = 0;
    Node *temp = head->next;
    while (temp != head)
    {
        index++;
        temp = temp->next;
    }
    index++;
    return index;
}

void deleteFirst(Node **r)
{
    Node *del;
    if ((*r) == NULL)
        return;

    else if ((*r)->next == (*r)) // only 1 Node Present
    {
        (*r)->next = (*r)->pre = NULL;
        (*r) = NULL;
    }

    else
    {
        (*r)->pre->next = (*r)->next;
        del = (*r);
        (*r) = (*r)->next;
        (*r)->pre = del->pre;
        del->pre = del->next = NULL;
        free(del);
    }
}

void deleteLast(Node **r)
{
    Node *del;
    if ((*r) == NULL)
        return;

    else if ((*r)->next == (*r))
    {
        (*r)->next = (*r)->pre = NULL;
        (*r) = NULL;
    }

    else
    {
        del = (*r)->pre;
        (*r)->pre = del->pre;
        del->pre->next = (*r);
        del->next = del->pre = NULL;
        free(del);
    }
}

void deleteInBetween(Node *r, int pos)
{
    int i;
    Node *del;
    Node *temp = r->next;

    for (i = 2; i < pos; i++)
    {
        temp = temp->next;
    }

    del = temp->next;
    temp->next = del->next;
    del->next = NULL;
    free(del);
}

int deleteByValue(Node *head, int data)
{
    Node *del;
    Node *temp = head->next;

    while (temp->next->data != data)
    {
        if (temp->next == head)
            return 0;
        temp = temp->next;
    }

    del = temp->next;
    temp->next = del->next;
    del->next = NULL;
    free(del);
    return 1;
}

int main()
{
    Node *r = NULL;
    int ch, data, pos, result;

    while (1)
    {
        printf("\n1. Append\n2. Display\n3. Insert First\n4. Search\n5. Count\n6. Delete First\n7. Delete Last\n8. Delete In Between\n9. Delete By Value\n11. Exit\nEnter a Choice : ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            printf("Enter a Data : ");
            scanf("%d", &data);
            append(&r, data);
            break;

        case 2:
            display(r);
            break;

        case 3:
            printf("Enter Data : ");
            scanf("%d", &data);
            insertFirst(&r, data);
            break;

        case 4:
            printf("Enter a Data : ");
            scanf("%d", &data);
            result = search(r, data);

            if (result != -1)
            {
                printf("Found at %d", result);
            }
            else
            {
                printf("Not Found !!");
            }
            break;
        case 5:
            if (r == NULL)
            {
                printf("Empty List!");
            }
            else
            {
                result = count(r);
                printf("count is %d", result);
            }
            break;

        case 6:
            deleteFirst(&r);
            break;

        case 7:
            deleteLast(&r);
            break;

        case 8:
            printf("Enter a Position : ");
            scanf("%d", &pos);
            if (pos == 1)
                deleteFirst(&r);
            else if (pos == count(r))
                deleteLast(&r);

            else if (pos > 1 && pos < count(r))
                deleteInBetween(r, pos);

            else
                printf("Invalid Position");

            break;

        case 9:
            printf("Enter a Data : ");
            scanf("%d", &data);

            if (r->data == data)
                deleteFirst(&r);
            else if (r->next->data == data)
                deleteLast(&r);

            else if (count(r) == 1)
                printf("NOT FOUND");

            else
            {
                if (deleteByValue(r, data) == 0)
                    printf("NOT FOUND");
            }

            break;

        case 11:
            exit(0);
            break;

        default:
            printf("Invalid Choice!");
            break;
        }
    }

    return 0;
}