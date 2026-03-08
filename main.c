/*
Name:-Gowthami S
Date:-20/09/2025
Description:-APC project(Arbitary precession calculator)
*/
#include "apc.h"
#include<stdio.h>
#include<string.h>
#include<ctype.h>

int main(int argc,char* argv[])
{
	/* Declare the pointers */
      
	Dlist *head1=NULL, *tail1=NULL;
    Dlist *head2=NULL, *tail2=NULL; 
    Dlist *headR=NULL,*tailR=NULL;

    if (argc < 4)
    {
        printf("Usage: ./a.out <operand1> <operator> <operand2>\n");
        return 1;
    }

	// Function to validate operands
    for (int argIndex = 1; argIndex <= 3; argIndex += 2) // check only argv[1] and argv[3]
    {
        char *arg = argv[argIndex];
        int start = 0;

        if (strlen(arg) > 1)
            start = 1;

        for (int i = start; i < strlen(arg); i++)
        {
            if (!isdigit(arg[i]))
            {
                printf("Error: Invalid operand '%s'. Only numbers are allowed.\n", arg);
                return 1;
            }
        }
    }

    /* Convert operands into linked lists */
    a_to_i(argv[1], &head1, &tail1); // First operand
    a_to_i(argv[3], &head2, &tail2); // Second operand

    /* Print both operands */
    printf("Operand 1: ");
    print_list(head1);

	Dlist *temp1=head1;
	int len1=0;
	while(temp1!=NULL)
	{
		len1++;
		temp1=temp1->next;
	}

    printf("Operand 2: ");
    print_list(head2);

	// Count digits in operand2
	Dlist *temp2=head2;
	int len2=0;
	while(temp2!=NULL)
	{
		len2++;
		temp2=temp2->next;
	}

	char operator=argv[2][0];


		switch (operator)
		{
			case '+':
				/* call the function to perform the addition operation */
                addition(&head1,&tail1,&head2,&tail2,&headR,&tailR);
				printf("Addition Result: ");
    			print_list(headR);
				break;
			case '-':	
				/* call the function to perform the subtraction operation */
				subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR, len1, len2);
				printf("Subtraction Result:  ");
				print_list(headR);
				break;

			case 'X':	
				/* call the function to perform the multiplication operation */
				multiplication(&head1,&tail1,&head2,&tail2,&headR,&tailR);
				printf("Multiplication Result: ");
				print_list(headR);
				break;
			case '/':	
				/* call the function to perform the division operation */
				if(division(&head1, &tail1, &head2, &tail2, &headR,&tailR,len1, len2)==DIVISION_BY_ZERO)
				{
					 printf("Error: Division by zero!\n");
					 break;
				}
				print_list(headR);
				break;
			default:
				printf("Invalid Input:- Try again...\n");
		}
	return 0;
}
