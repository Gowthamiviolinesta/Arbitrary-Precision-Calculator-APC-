#include "apc.h"
#include<stdio.h>
#include<stdlib.h>

int digit_to_list(Dlist **head, Dlist **tail, int data)
{
    //insert last

    // Create a new node
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL)
        return FAILURE;

    new->prev = NULL;
    new->data = data;
    new->next = NULL;

    // If list is empty
    if (*head == NULL && *tail == NULL)
    {
        *head = new;
        *tail = new;
    }
    //list not empty
    else
    {
        new->prev = *tail;
        (*tail)->next = new;
        *tail = new;
    }
    return SUCCESS;
}

int insert_first(Dlist **head ,Dlist **tail ,int data)
{
    //create a new node
    Dlist *new=malloc(sizeof(Dlist));
    if(new==NULL)
    return FAILURE;//check memory allocated or not
    
    new->prev=NULL;
    new->next=NULL;
    new->data=data;
    // empty list
    if(*head==NULL)
    {
        *tail=new;
        *head=new;
        return SUCCESS;
    }
    //list non empty
    else
    {
        new->next=(*head);
       (*head)->prev=new;
       *head=new;
       return SUCCESS;
    }
}

void a_to_i(char *operand, Dlist **head, Dlist **tail)
{
    int i = 0;
    while (operand[i])
    {
        int num = operand[i] - '0';
        digit_to_list(head, tail, num);
        i++;
    }
}

void print_list(Dlist *head)
{
    if (head == NULL)
    {
        printf("INFO: List is empty\n");
        return;
    }
    printf("Head -> ");
    while (head)
    {
        printf("%d", head->data);
        head = head->next;
        if (head)
            printf(" -> ");
    }
    printf(" <- Tail\n");
}
int compare_last(Dlist *head1, Dlist *head2, int len1, int len2)
{
    if (len1 > len2)
        return 1;
    else if (len1 < len2)
        return -1;
    else
    {
        Dlist *temp1 = head1;
        Dlist *temp2 = head2;

        while (temp1 && temp2)
        {
            if (temp1->data > temp2->data)
                return 1;
            else if (temp1->data < temp2->data)
                return -1;

            temp1 = temp1->next;
            temp2 = temp2->next;
        }
        return 0; // both numbers are equal
    }
}
void free_list(Dlist **head, Dlist **tail)
{
    Dlist *temp = *head;
    while (temp)
    {
        Dlist *next = temp->next;
        free(temp);
        temp = next;
    }
    *head = NULL;
    *tail = NULL;
}