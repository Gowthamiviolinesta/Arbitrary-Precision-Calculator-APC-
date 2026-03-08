#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR)
{
    Dlist *temp2 = *tail2;
    int carry = 0, product = 0, count = 0;

    // Temporary list to store current partial product
    Dlist *headR1 = NULL, *tailR1 = NULL;
	//outer loop
    while (temp2)
    {
        Dlist *temp1 = *tail1;
        carry = 0;

        // Add zero shifting for each iteration (like manual multiplication)
        for (int i = 0; i < count; i++)
        {
            digit_to_list(&headR1, &tailR1, 0);
        }

        // Multiply temp2 digit with all digits of first number
        while (temp1)
        {
            product = temp2->data * temp1->data + carry;
			if(product>9)
			{
				insert_first(&headR1, &tailR1, product % 10); // store digit
				carry = product / 10;
			}
			else
			{
				insert_first(&headR1, &tailR1, product); 
				carry=0;
			}

            temp1 = temp1->prev;
        }

        if (carry > 0)
        {
            insert_first(&headR1, &tailR1, carry);
        }

        // If it's the first iteration, directly move headR1 into headR
        if (count == 0)
        {
            *headR = headR1;
            *tailR = tailR1;
        }
        else
        {
            // Add current result (headR) and new partial product (headR1)
            Dlist *finalHead = NULL, *finalTail = NULL;

            addition(headR, tailR, &headR1, &tailR1, &finalHead, &finalTail);

            // Update main result to final sum
            *headR = finalHead;
            *tailR = finalTail;
        }

        // Reset headR1 and tailR1 for next iteration
        headR1 = NULL;
        tailR1 = NULL;

        count++;
        temp2 = temp2->prev;
    }

    return 0;
}