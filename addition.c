#include "apc.h"

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR,Dlist **tailR)
{
	Dlist *temp1=*tail1;
	Dlist *temp2=*tail2;
	int carry=0,data=0;
	//equal digits
	while(temp1 && temp2)
	{
		data = temp1 -> data + temp2 -> data + carry;
        carry=0;
		if(data>9)
		{
			data=data%10;
			insert_first(headR , tailR , data);
			carry=1;
		}
		else
		{
			insert_first(headR , tailR , data);
		}
		temp1=temp1->prev;
		temp2=temp2->prev;
	}

	// unequal digits
    //Handles remaining digits of first list + carry.
    while (temp1)
    {
        data = temp1->data + carry;

        if (data > 9)
        {
            data = data % 10;
            insert_first(headR, tailR, data);
            carry = 1;
        }
        else
        {
            insert_first(headR, tailR, data);
            carry = 0;
        }

        temp1 = temp1->prev;
    }

    // unequal digits
    //Handles remaining digits of second list + carry.
    while (temp2)
    {
        data = temp2->data + carry;

        if (data > 9)
        {
            data = data % 10;
            insert_first(headR, tailR, data);
            carry = 1;
        }
        else
        {
            insert_first(headR, tailR, data);
            carry = 0;
        }

        temp2 = temp2->prev;
    }
    //Adds an extra digit if there's still a carry after all digits are done.
	if(carry==1)
	{
		insert_first(headR , tailR , carry);
		carry=0;
	}

}
