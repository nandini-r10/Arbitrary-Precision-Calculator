
#include "apc.h"

/* Function to multiply two numbers using Doubly Linked List */
void multiplication(node *tail1, node *tail2,
                    node **headR, node **tailR)
{
    node *temp1, *temp2;
    node *result;
    int carry, product, sum;

    /* If any operand is NULL, return */
    if (tail1 == NULL || tail2 == NULL)
        return;

    /* Create n + m nodes initialized with zero */
    temp1 = tail1;
    temp2 = tail2;

    int count = 0;

    while (temp1 != NULL)
    {
        count++;
        temp1 = temp1->prev;
    }

    temp1 = tail2;

    while (temp1 != NULL)
    {
        count++;
        temp1 = temp1->prev;
    }

    /* Initialize result DLL with zeros */
    for (int i = 0; i < count; i++)
    {
        insert_last(headR, tailR, 0);
    }

    /* Start multiplication from the last digit */
    temp1 = tail1;

    while (temp1 != NULL)
    {
        carry = 0;

        /* Start from the last digit of second number */
        temp2 = tail2;

        result = *tailR;

        while (temp2 != NULL)
        {
            /* Multiply two digits and add existing digit and carry */
            product = temp1->data * temp2->data;

            sum = product + result->data + carry;

            /* Store the unit digit */
            result->data = sum % 10;

            /* Calculate carry */
            carry = sum / 10;

            /* Move towards the previous digit */
            result = result->prev;
            temp2 = temp2->prev;
        }

        /* Add remaining carry */
        while (carry != 0 && result != NULL)
        {
            sum = result->data + carry;

            result->data = sum % 10;
            carry = sum / 10;

            result = result->prev;
        }

        /* Move to previous digit of first number */
        temp1 = temp1->prev;
    }

    /* Remove leading zeros from result */
    remove_pre_zeros(headR);
}
