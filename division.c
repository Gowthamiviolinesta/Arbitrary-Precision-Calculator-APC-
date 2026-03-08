#include "apc.h"

int division(Dlist **head1, Dlist **tail1, 
             Dlist **head2, Dlist **tail2, 
             Dlist **headR, Dlist **tailR,
             int len1, int len2)
{
    // Check for division by zero
    if((*head2)->data == 0)
    {
        return DIVISION_BY_ZERO;
    }

    // Compare dividend and divisor
    int cmp = compare_last(*head1, *head2, len1, len2);

    // Dividend < Divisor → Quotient = 0
    if (cmp == -1)
    {
        insert_first(headR, tailR, 0);
        return SUCCESS;
    }

    // Dividend == Divisor → Quotient = 1
    if (cmp == 0)
    {
        insert_first(headR, tailR, 1);
        return SUCCESS;
    }

    long long int count = 0;
    Dlist *tempHead = NULL, *tempTail = NULL;

    // Perform repeated subtraction until dividend < divisor
    while (compare_last(*head1, *head2, len1, len2) >= 0)
    {
        // Clear previous temp result
        tempHead = NULL;
        tempTail = NULL;

        // Perform subtraction: head1 - head2 → store result in tempHead
        subtraction(head1, tail1, head2, tail2, &tempHead, &tempTail, len1, len2);

        // Free old dividend
        free_list(head1, tail1);

        // Update dividend with subtraction result
        *head1 = tempHead;
        *tail1 = tempTail;

        // Update len1 with new dividend length
        Dlist *tmp = *head1;
        len1 = 0;
        while (tmp != NULL)
        {
            len1++;
            tmp = tmp->next;
        }

        count++;
    }

    // Convert quotient count to linked list
    if (count == 0)
    {
        insert_first(headR, tailR, 0);
    }
    else
    {
        while (count > 0)
        {
            insert_first(headR, tailR, count % 10);
            count /= 10;
        }
    }

    return SUCCESS;
}