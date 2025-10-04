#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *next;
} Node;

void append(Node **r, int data)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if ((*r) == NULL)
    {
        (*r) = newNode;
    }
    else
    {
        Node *temp = (*r);
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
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

void insertfirst(Node **r, int data)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;

    newNode->next = (*r);
    (*r) = newNode;
}
int count(Node *head)
{
    int cnt = 0;
    while (head)
    {
        head = head->next;
        cnt++;
    }
    return 0;
}
void insertinbetween(Node *head, int pos, int data)
{
    int i;
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    Node *temp = head;

    for (i = 1; i < pos - 1; i++)
    {
        temp = temp->next;
    }
    newNode->next=temp->next;
    temp->next=newNode;
} 
void deletefisrt (Node **r)
{
    Node *del=(*r);
    (*r)=(*r)->next;
    del ->next=NULL;
    free
}   
    int main()
    {
        Node *head = NULL;
        int ch;
        int data;

        while (1)
        {
            printf("1. Append\n2. Display\n3. Insert First\n10. Exit\nEnter a Choice : ");
            scanf("%d", &ch);

            switch (ch)
            {
            case 1:
                printf("Enter a Data : ");
                scanf("%d", &data);
                append(&head, data);
                break;

            case 2:
                display(head);
                break;

            case 3:
                printf("Enter a Data : ");
                scanf("%d", &data);
                insertfirst(&head, data);

            case 10:
                return 0;

            default:
                printf("INVALID CHOICE !!");
            }
        }
    }