
#include <stdio.h>
#include <stdlib.h>
#include "apc.h"

/* Insert a digit at the end of DLL */
static void div_insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));

    if (new == NULL)
        return;

    new->data = data;
    new->prev = *tail;
    new->next = NULL;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }
}

/* Remove leading zeros from remainder DLL */
static void div_remove_zeros(node **head, node **tail)
{
    while (*head != NULL && (*head)->data == 0 &&
           *head != *tail)
    {
        node *temp = *head;

        *head = (*head)->next;
        (*head)->prev = NULL;

        free(temp);
    }
}

/* Check whether divisor is zero */
static int div_is_zero(node *head)
{
    while (head != NULL)
    {
        if (head->data != 0)
            return 0;

        head = head->next;
    }

    return 1;
}

/* Compare two DLL numbers */
static int div_compare(node *head1, node *head2)
{
    node *temp1 = head1;
    node *temp2 = head2;

    int count1 = 0;
    int count2 = 0;

    /* Count digits in first number */
    while (temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    /* Count digits in second number */
    while (temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    /* Compare number of digits */
    if (count1 > count2)
        return 1;

    if (count1 < count2)
        return -1;

    /* Compare digit by digit */
    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}

/* Subtract divisor from remainder */
static void div_subtract(node **headR, node **tailR, node *head2, node *tail2)
{
    node *temp1 = *tailR;
    node *temp2 = tail2;

    int borrow = 0;
    int diff;

    /* Perform subtraction from right to left */
    while (temp1 != NULL)
    {
        diff = temp1->data - borrow;

        if (temp2 != NULL)
        {
            diff = diff - temp2->data;
            temp2 = temp2->prev;
        }

        borrow = 0;

        if (diff < 0)
        {
            diff = diff + 10;
            borrow = 1;
        }

        temp1->data = diff;

        temp1 = temp1->prev;
    }

    /* Remove leading zeros */
    div_remove_zeros(headR, tailR);
}

/* Main division function */
void division(node *head1, node *head2,
              node **headR, node **tailR)
{
    node *remHead = NULL;
    node *remTail = NULL;

    node *temp;
    node *divTail = head2;

    int quotient_digit;

    /* Initialize result DLL */
    *headR = NULL;
    *tailR = NULL;

    /* Check for NULL operands */
    if (head1 == NULL || head2 == NULL)
        return;

    while(divTail->next != NULL)
    {
        divTail = divTail->next;
    }

    /* Check division by zero */
    if (div_is_zero(head2))
    {
        printf("ERROR: Division by zero\n");
        return;
    }

    /* Process every digit of dividend */
    temp = head1;

    while (temp != NULL)
    {
        /* Bring down the next digit */
        div_insert_last(&remHead, &remTail, temp->data);

        /* Remove unnecessary leading zeros */
        div_remove_zeros(&remHead, &remTail);

        quotient_digit = 0;

        /* Subtract divisor until remainder is smaller */
        while (div_compare(remHead, head2) >= 0)
        {
            div_subtract(&remHead, &remTail,
                         head2, NULL);

            quotient_digit++;
        }

        /* Store quotient digit */
        div_insert_last(headR, tailR, quotient_digit);

        /* Move to next dividend digit */
        temp = temp->next;
    }

    /* Calculate 10 decimal places */
    for (int i = 0; i < 10; i++)
    {
        /* Bring down zero */
        div_insert_last(&remHead, &remTail, 0);

        div_remove_zeros(&remHead, &remTail);

        quotient_digit = 0;

        /* Perform subtraction */
        while (div_compare(remHead, head2) >= 0)
        {
            div_subtract(&remHead, &remTail,
                         head2, divTail);

            quotient_digit++;
        }

        /* Store decimal quotient digit */
        div_insert_last(headR, tailR, quotient_digit);
    }

    /* Remove leading zeros from quotient */
    div_remove_zeros(headR, tailR);

    /* Free temporary remainder DLL */
    while (remHead != NULL)
    {
        temp = remHead;
        remHead = remHead->next;
        free(temp);
    }
}
