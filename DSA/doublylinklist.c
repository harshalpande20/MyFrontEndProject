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

void display(Node *head)
{
    while (head != NULL)
    {
        printf("%d\n", head->data);
        head = head->next;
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

void deleteFirst(Node **r)
{
    if ((*r)->next == NULL)
        (*r) = NULL;
    else
    {
        Node *del = (*r);
        (*r) = (*r)->next;
        del->next = NULL;
        (*r)->pre = NULL;
        free(del);
    }
}

void deleteLast(Node **r)
{
    if ((*r)->next == NULL)
        (*r) = NULL;
    else
    {
        Node *temp = (*r);
        while (temp->next->next != NULL)
            temp = temp->next;
        temp->next->pre = NULL;
        temp->next = NULL;
    }
}

void insertBetween(Node *head, int pos, int data)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    Node *temp = head;
    int i;

    for (i = 2; i < pos; i++)
    {
        temp = temp->next;
    }

    newNode->next = temp->next;
    newNode->pre = temp;
    temp->next->pre = newNode;
    temp->next = newNode;
}

void deleteBetween(Node *head, int pos)
{
    Node *temp = head;
    Node *del;
    int i;

    for (i = 2; i < pos; i++)
    {
        temp = temp->next;
    }

    del = temp->next;

    temp->next = del->next;
    del->next->pre = temp;
    del->next = del->pre = NULL;

    free(del);
}

void deleteByValue(Node *head, int data)
{
    Node *result = search(head, data);
    Node *del;

    if (result == NULL)
    {
        printf("Not Found!!");
        return;
    }

    del = result;
    result = result->pre;

    result->next = del->next;
    if (del->next != NULL)
        del->next->pre = result;
    del->next = del->pre = NULL;

    free(del);
}

int main()
{

    int data, ch, result, pos;
    Node *head = NULL;
    Node *temp;

    while (1)
    {
        printf("1. Append\n2. Insert First\n3. Display\n4. Serach\n5. Count\n6. deleteFirst\n7. deleteLast\n8. Insert Between\n9. Delete Between\n10. Delete By Value 11. Exit\nEnter Choice : ");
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
                printf("Not Found !!!\n");
            else
                printf("Found!!!\n");
            break;

        case 5:
            printf("Count of Node is %d\n", count(head));
            break;

        case 6:
            if (head == NULL)
            {
                printf("\nLinked List is Empty!!!\n");
                continue;
            }
            deleteFirst(&head);
            break;
        case 7:
            if (head == NULL)
            {
                printf("\nLinked List is Empty!!!\n");
                continue;
            }
            deleteLast(&head);
            break;
        case 8:
            printf("Enter Position : ");
            scanf("%d", &pos);
            if (pos > 0 && count(head) + 1 >= pos)
            {
                printf("Enter a Data : ");
                scanf("%d", &data);

                if (pos == 1)
                    insertFirst(&head, data);
                else if (count(head) + 1 == pos)
                    append(&head, data);
                else
                    insertByPosition(head, pos, data);
            }
            else
                printf("Invalid Position!");
            break;
        case 9:
            if (head == NULL)
            {
                printf("Linked List is Empty!!");
                continue;
            }
            printf("Enter a Position : ");
            scanf("%d", &pos);

            if (pos > 0 && pos <= count(head))
            {
                if (pos == 1)
                    deleteFirst(&head);
                else if (pos == count(head))
                    deleteLast(&head);
                else
                    deleteBetween(head, pos);
            }
            else
            {
                printf("Invalid Position!!");
            }
            break;

        case 10:
            if (head == NULL)
            {
                printf("Linked List is Empty!!");
                continue;
            }
            printf("Enter a Data : ");
            scanf("%d", &data);
            if (head->data = data)
            {
                deleteFirst(&head);
            }
            else
            {
                deleteByValue(head, data);
            }
            break;

        case 11:
            exit(0);
            break;

        default:
            printf("Invalid Choice !!!");
            break;
        }
    }

    return 0;
}