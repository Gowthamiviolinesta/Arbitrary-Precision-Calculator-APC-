#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1, 
                Dlist **head2, Dlist **tail2, 
                Dlist **headR, Dlist **tailR, 
                int len1, int len2)
{
    int negativeFlag = 0;

    // Compare which list is bigger
    int cmp = compare_last(*head1, *head2, len1, len2);

    // If second number is bigger → swap
    if (cmp == -1)
    {
        Dlist *tempHead = *head1;
        Dlist *tempTail = *tail1;
        *head1 = *head2;
        *tail1 = *tail2;
        *head2 = tempHead;
        *tail2 = tempTail;

        negativeFlag = 1; // Final result will be negative
    }
    else if (cmp == 0)
    {
        // Numbers are equal → result is 0
        insert_first(headR, tailR, 0);
        return SUCCESS;
    }

    int borrow = 0;

    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    while (temp1 != NULL || temp2 != NULL)
    {
        int num1 = (temp1 != NULL) ? temp1->data : 0;
        int num2 = (temp2 != NULL) ? temp2->data : 0;

        // Apply borrow first
        if (borrow == 1)
        {
            num1 -= 1;
            borrow = 0;
        }

        // If borrowing needed
        if (num1 < num2)
        {
            num1 += 10;
            borrow = 1;
        }

        // Insert result digit at the beginning
        insert_first(headR, tailR, num1 - num2);

        if (temp1) temp1 = temp1->prev;
        if (temp2) temp2 = temp2->prev;
    }

    // Remove leading zeros
    while (*headR && (*headR)->data == 0 && (*headR)->next != NULL)
    {
        Dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }

    // If negative result → multiply first node by -1
    if (negativeFlag == 1)
    {
        (*headR)->data *= -1;
    }

    return SUCCESS;
}