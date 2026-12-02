/* 
    Project  : Arithmetic Precision Calculator 
    Athored  : PAVAN KUMAR J
    Roll No. : 26015_222 
    Language : C

Description :

            This project implements an Arithmetic Precision Calculator (APC) that can perform 
    arithmetic operations on large numbers represented as double linked lists. The calculator supports 
    addition, subtraction, multiplication, and division of large integers.

        The calculator takes input in the form of command-line arguments, where the first argument is the
    first operand, the second argument is the operator, and the third argument is the second operand. 
    The operands can be large integers, and the operator can be one of the following: +, -, *, /.

*/

#include<stdio.h>
#include "main.h"

int main(int argc,char* argv[])
{
    // Check for valid number of arguments
    if(argc != 4)
    {
        printf("Invalid Argument Count\n");
        printf("You Must Pass as : <op1> (operation) <op2> \n");
        return 0;
    }
    // Check for valid operator
    char ch=argv[2][0];
    if(ch!='+' && ch!='-' && ch!='*' && ch!='/' && ch!='x' && ch!='X')
    {
        printf("Invalid operator.....\n");
        printf("The Operator must be ( + , - , X , / ) not %c\n",ch);
        return 0;
    }

    // Check for valid operands
    int len=strlen(argv[1]),f_minus_op1=0,f_minus_op2=0;
    for(int i=0;i<len;i++)
    {
        if(argv[1][0]=='-')
        {
            f_minus_op1=1;
            break;
        }
        if(isdigit(argv[1][i]) == 0 && ( argv[1][i] != '-'||  argv[1][i] != '+' ))
        {
            printf("Invalid Operand 1.. \nInvalid Character entered...\nEnter only digits (0-9) & \'-\' in the operand\n");
            return 0;
        }
    }
    // Check for valid operands
    len=strlen(argv[3]);
    for(int i=0;i<len;i++)
    { 
        if(argv[3][0]=='-')
        {
            f_minus_op2=1;
            break;
        }
        if(isdigit(argv[3][i])==0 && ( argv[3][i] != '-'||  argv[3][i] != '+' ))
        {
            printf("Invalid Operand 2.. \nInvalid Character entered...\nEnter only digits (0-9) & \'-\' in the operand\n");
            return 0;
        }
    }
    //  Create Double Linked List for both operands
    Dlist*head1=NULL,*head2=NULL;
    Dlist*tail1=NULL,*tail2=NULL;
    
    if(creat_node(&head1,&tail1,&argv[1],f_minus_op1 )== FAILURE)
    {
        printf("Issue to create a Double Linked list for Operand 1.\n");
        return 0;
    }
    else
    printf("Double Linked list Created...\n");

    if(creat_node(&head2,&tail2,&argv[3],f_minus_op2)== FAILURE)
    {
        printf("Issue to create a Double Linked list for Operand 2.\n");
        return 0;
    }
    else
    printf("Double Linked list Created...\n");
    printf("\nOperand 1 : ");
    print_list(head1,tail1);
    printf("Operand 2 : ");
    print_list(head2,tail2);
    Dlist*rhead=NULL;
    Dlist*rtail=NULL;
    
    // Perform the operation based on the operator provided
    switch(operation(ch,f_minus_op1,f_minus_op2))
    {
         // Handle addition and subtraction
        case '+':
        case '-':
        {
            int is_sub = (ch == '+') ? (f_minus_op1 != f_minus_op2) : (f_minus_op1 == f_minus_op2);
            int cmp = compare_lists(head1, head2);

            if (is_sub == 0) 
            {
                if (add(&head1, &tail1, &head2, &tail2, &rhead, &rtail) == FAILURE)
                {
                    printf("Error to Perform Operation\n");
                    return 0;
                }
                int neg = 0;
                if (ch == '+') {
                    if (f_minus_op1 == 1 && f_minus_op2 == 1) neg = 1;
                } else {
                    if (f_minus_op1 == 1 && f_minus_op2 == 0) neg = 1;
                }
                if (neg && rhead) 
                {
                    rhead->data = -(rhead->data);
                }
            } 
            else 
            {
                if (cmp >= 0) 
                {
                    if (sub(&head1, &tail1, &head2, &tail2, &rhead, &rtail) == FAILURE)
                    {
                        printf("Error to Perform Operation\n");
                        return 0;
                    }
                } 
                else 
                {
                    if (sub(&head2, &tail2, &head1, &tail1, &rhead, &rtail) == FAILURE)
                    {
                        printf("Error to Perform Operation\n");
                        return 0;
                    }
                }

                int neg = 0;
                if (ch == '+') 
                {
                    if (cmp >= 0) {
                        if (f_minus_op1 == 1) neg = 1;
                    } 
                    else {
                        if (f_minus_op2 == 1) neg = 1;
                    }
                } 
                else 
                {
                    if (cmp >= 0) {
                        if (f_minus_op1 == 1 && f_minus_op2 == 1) 
                            neg = 1;
                        else if (f_minus_op1 == 0 && f_minus_op2 == 0) 
                            neg = 0;
                    } else {
                        if (f_minus_op1 == 1 && f_minus_op2 == 1)
                             neg = 0;
                        else if (f_minus_op1 == 0 && f_minus_op2 == 0) 
                            neg = 1;
                    }
                }
                if (neg && rhead) rhead->data = -rhead->data;
            }

            printf("\nRes : ");
            print_list(rhead, rtail);
            print_list_wo_c(rhead, rtail);
            break;
        }
        // Handle multiplication
        case '*':
        case 'x':
        case 'X':
            if(mul(&head1,&tail1,&head2,&tail2,&rhead,&rtail) == FAILURE)
            {
                printf("Error to Perform '*' Operation\n");
                return 0;
            }
            if(f_minus_op1 != f_minus_op2 && rhead)
                rhead->data = -rhead->data;
            printf("\nRes : ");
            print_list(rhead,rtail);
            print_list_wo_c(rhead,rtail);
            break;
        // Handle division
        case '/':{
            int zero = 1;
            for (Dlist *p = head2; p; p = p->next)
                if (p->data != 0) { zero = 0; break; }
            if (zero)
            {
                printf("Undefined Behaviour (division by zero)\n");
                return 0;
            }

            if (division(&head1, &tail1, &head2, &tail2, &rhead, &rtail) == FAILURE)
            {
                printf("Error to Perform '/' Operation\n");
                return 0;
            }

            if(f_minus_op1 != f_minus_op2 && rhead)
                rhead->data = -rhead->data;

            printf("\nRes : ");
            print_list(rhead, rtail);
            print_list_wo_c(rhead, rtail);
            break;
        }
    }
    return 0;
}
        