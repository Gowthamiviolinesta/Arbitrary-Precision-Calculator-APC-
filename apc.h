#ifndef APC_H
#define APC_H

#include<stdio.h>
#include<stdlib.h>

#define SUCCESS 0
#define FAILURE -1
#define DIVISION_BY_ZERO -2

typedef struct node
{
	struct node *prev;
	int data;
	struct node *next;
}Dlist;

/* Include the prototypes here */
int digit_to_list(Dlist **head, Dlist **tail, int data);

void a_to_i(char *operand, Dlist **head, Dlist **tail);

void print_list(Dlist *head);

int compare_last(Dlist *head1, Dlist *head2, int len1, int len2);

void free_list(Dlist **head, Dlist **tail);

int insert_first(Dlist **head ,Dlist **tail ,int data);
/*Addition */
int addition(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*subtraction*/
int subtraction(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR,int len1, int len2);

/*Multiplication*/
int multiplication(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);


/*Division */
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR,int len1,int len2);
#endif
