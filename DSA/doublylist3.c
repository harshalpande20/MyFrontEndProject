#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *next, *pre;

} Node;

void append(Node **r, int data)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = newNode->pre = NULL;

    if ((*r) == NULL)
        (*r) = newNode;
    else
    {
        Node *temp = (*r);
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
        newNode->pre = temp;
    }
}

void display(Node *head)
{
    while (head != NULL)
    {
        printf("%d\n", head->data);
        head = head->next;
    }
}

void insertFirst(Node **r, int data)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = newNode->pre = NULL;

    if ((*r) == NULL)
        (*r) = newNode;

    else
    {
        newNode->next = (*r);
        (*r)->pre = newNode;
        (*r) = newNode;
    }
}

Node *search(Node *r, int data)
{
    while (r != NULL)
    {
        if (r->data == data)
            return r;
        r = r->next;
    }
    return NULL;
}

int count(Node *head)
{
    int cnt = 0;
    while (head != NULL)
    {
        cnt++;
        head = head->next;
    }

    return cnt;
}

int main()
{
    Node *head = NULL;
    Node *temp;
    int data, ch, pos, result;

    while (1)
    {
        printf("1. Append\n2. Insert First\n3. Display\n4. Search\n5. Count\n6. Delete First\n7. Exit\nEnter a Choice  ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            printf("Enter a Data : ");
            scanf("%d", &data);
            append(&head, data);
            break;

        case 2:
            printf("Enter a Data : ");
            scanf("%d", &data);
            insertFirst(&head, data);
            break;

        case 3:
            display(head);
            break;

        case 4:
            printf("Enter a Data : ");
            scanf("%d", &data);

            temp = search(head, data);
            if (temp == NULL)
                printf("NOT FOUND!!");
            else
                printf("FOUND !!");
            break;

        case 5:
            printf("Count of Node is %d\n", count(head));
            break;

        default:
            printf("INVALID CHOICE !!");
            break;
        }
    }
}
