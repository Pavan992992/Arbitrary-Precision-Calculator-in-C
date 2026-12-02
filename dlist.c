#include "main.h"
#include<stdio.h>

//  Function to determine the effective operation based on the signs of the operands
char operation(char op,int f_minus_op1,int f_minus_op2)
{
    if(op=='+' && f_minus_op1==0 && f_minus_op2==0)
        return '+';
    else if(op=='-' && f_minus_op1==0 && f_minus_op2==0)
        return '-';
    else if((op=='*' || op=='x' || op=='X') && f_minus_op1==0 && f_minus_op2==0)
        return '*';
    else if(op=='/' && f_minus_op1==0 && f_minus_op2==0)
        return '/';


    else if(op=='+' && f_minus_op1==1 && f_minus_op2==0)
        return '-';
    else if(op=='+' && f_minus_op1==0 && f_minus_op2==1)    
        return '-';
    else if(op=='+' && f_minus_op1==1 && f_minus_op2==1)
        return '+';     
        
        
    else if(op=='-' && f_minus_op1==1 && f_minus_op2==0)
        return '-';     
    else if(op=='-' && f_minus_op1==0 && f_minus_op2==1)
        return '+';                                 
    else if(op=='-' && f_minus_op1==1 && f_minus_op2==1)
        return '-';

    else if((op=='*' || op=='x' || op=='X') && f_minus_op1==1 && f_minus_op2==0)
        return '*';
    else if((op=='*' || op=='x' || op=='X') && f_minus_op1==0 && f_minus_op2==1)
        return '*';
    else if((op=='*' || op=='x' || op=='X') && f_minus_op1==1 && f_minus_op2==1)
        return '*';


    else if(op=='/' && f_minus_op1==1 && f_minus_op2==0 )
        return '/';
    else if(op=='/' && f_minus_op1==0 && f_minus_op2==  1)
        return '/';             
    else if(op=='/' && f_minus_op1==1 && f_minus_op2==1)
        return '/';
    else 
        return 'e';
}

// Function to create a double linked list from the given data
int creat_node(Dlist** head,Dlist**tail,char* data[],int f_minus_op)
{
    char ch;
    int i=0;
    while(data[0][i] != '\0')
    {
        if(f_minus_op==1 && i==0)
        {
            i++;
            continue;
        }
        ch=data[0][i]-'0';
        Dlist*new=malloc(sizeof(Dlist));
        if(new==NULL)
        {
            return FAILURE;
        }
        new->data=ch;
        if(*head==NULL && *tail == NULL)
        {
            new->prev=NULL;
            new->next=NULL;
            *head=*tail=new;
        }
        else{
            new->next=NULL;
            new->prev=*tail;
            (*tail)->next=new;
            *tail=new;
        }
        i++;
    }
    if( data[0][i] == '\0')
        return SUCCESS;
    return FAILURE;
}

//  Function to print the double linked list
void print_list(Dlist *head,Dlist*tail)
{
    /* Cheking the list is empty or not */
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
	else
	{
	    printf("Head -> ");
	    while (head)		
	    {
		    /* Printing the list */
		    printf("%d <-", head -> data);
		    /* Travering in forward direction */
		    head = head -> next;
		    if (head)
		        printf("> ");
	    }
    	printf(" Tail\n");
    }
}
//  Function to print the double linked list without any characters
void print_list_wo_c(Dlist *head,Dlist*tail)
{
    /* Cheking the list is empty or not */
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
	else
	{
	    while (head)		
	    {
		    /* Printing the list */
		    printf("%d", head -> data);

		    /* Travering in forward direction */
		    head = head -> next;
	    }
    }
    printf("\n");
}
//  Function to add two double linked lists
int add(Dlist** head1,Dlist** tail1,Dlist** head2,Dlist** tail2,Dlist** rhead,Dlist** rtail)
{
    Dlist*op1_temp=*tail1;
    Dlist*op2_temp=*tail2;
    if(*head1==NULL && *tail1==NULL || *head2==NULL && *tail2==NULL)
    {
        printf("List is Empty\n");
        return FAILURE;
    }
    int carry=0,op1,op2,res=0;
    while(op1_temp != NULL || op2_temp != NULL)
    {
        if(op1_temp != NULL)
            op1=op1_temp->data;
        else 
            op1=0;
        if(op2_temp != NULL)
            op2=op2_temp->data;
        else
            op2=0;
        res=op1+op2+carry;
        carry=0;
        if(res>9)
        {
            carry=res/10;
            res=res%10;
        }
        Dlist*new=malloc(sizeof(Dlist));
        if(new==NULL)
            return FAILURE;
        if(*rhead==NULL && *rtail==NULL)
        {
            new->next=NULL;
            new->prev=NULL;
            new->data=res;
            *rhead=*rtail=new;
        }
        else{
            new->data=res;
            new->next=*rhead;
            new->prev=NULL;
            (*rhead)->prev=new;
            *rhead=new;
        }
        if(op1_temp != NULL)
        {
            op1_temp=op1_temp->prev;
        }
        if(op2_temp != NULL)
        {
            op2_temp=op2_temp->prev;
        }
    }
    if(carry >0)
    {
        Dlist*new=malloc(sizeof(Dlist));
        new->data=carry;
        new->next=*rhead;
        new->prev=NULL;
        (*rhead)->prev=new;
        *rhead=new;
    }
    return SUCCESS;
}

// Function to subtract two double linked lists
int sub(Dlist** head1,Dlist** tail1,Dlist** head2,Dlist** tail2,Dlist** rhead,Dlist** rtail)
{
    Dlist*op1_temp=*tail1;
    Dlist*op2_temp=*tail2;
    if(*head1==NULL && *tail1==NULL || *head2==NULL && *tail2==NULL)
    {
        printf("List is Empty\n");
        return 0;
    }
    int barow=0,op1=0,op2=0,res=0;
    while(op1_temp != NULL || op2_temp !=NULL)
    {
        if(op1_temp != NULL)
            op1=op1_temp->data;
            
        if(op2_temp != NULL)
            op2=op2_temp->data;
        else
            op2=0;
        op1-=barow;
        barow=0;
        if(op1 < op2  && op1_temp != NULL)
        {
            op1=op1+10;
            barow=1;
        }
        
        res=op1-op2;
        Dlist*new=malloc(sizeof(Dlist));
        if(new==NULL)
            return FAILURE;
        if(*rhead==NULL && *rtail==NULL)
        {
            new->next=NULL;
            new->prev=NULL;
            new->data=res;
            *rhead=*rtail=new;
        }
        else{
            new->data=res;
            new->next=*rhead;
            new->prev=NULL;
            (*rhead)->prev=new;
            *rhead=new;
        }
        if(op1_temp != NULL)
        {
            op1_temp=op1_temp->prev;
        }
        if(op2_temp != NULL)
        {
            op2_temp=op2_temp->prev;
        }
    }
    return SUCCESS;
}

// Function to multiply two double linked lists
int mul(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **rhead, Dlist **rtail)
{
    
    if (*head1 == NULL || *head2 == NULL)
        return FAILURE;

    *rhead = *rtail = NULL;
    Dlist *zero = malloc(sizeof(Dlist));
    if (!zero) 
    return FAILURE;
    zero->data = 0;
    zero->prev = zero->next = NULL;
    *rhead = *rtail = zero;

    int shift = 0;                    
    for (Dlist *p2 = *tail2; p2 != NULL; p2 = p2->prev, shift++)
    {
        int op2 = p2->data;
        int carry = 0;
 
        Dlist *p_h = NULL, *p_t = NULL;
 
        for (int k = 0; k < shift; k++)
        {
            Dlist *new = malloc(sizeof(Dlist));
            if (!new) 
                return FAILURE;
            new->data = 0;
            new->prev = NULL;
            new->next = p_h;
            if (!p_h) 
                p_t = new;
            else      
                p_h->prev = new;
            p_h = new;
        }
 
        for (Dlist *p1 = *tail1; p1 != NULL; p1 = p1->prev)
        {
            int prod = (p1->data * op2) + carry;
            int digit = prod % 10;
            carry    = prod / 10;

            Dlist *n = malloc(sizeof(Dlist));
            if (!n) 
                return FAILURE;
            n->data = digit;
            n->prev = NULL;
            n->next = p_h;
            if (!p_h) 
                p_t = n;
            else      
                p_h->prev = n;
            p_h = n;
        }
 
        while (carry > 0)
        {
            Dlist *n = malloc(sizeof(Dlist));
            if (!n) 
                return FAILURE;
            n->data = carry % 10;
            carry   /= 10;
            n->prev = NULL;
            n->next = p_h;
            if (!p_h) 
                p_t = n;
            else      
                p_h->prev = n;
            p_h = n;
        }
 
        Dlist *new_rhead = NULL, *new_rtail = NULL;
        if (add(&p_h, &p_t, rhead, rtail, &new_rhead, &new_rtail) != SUCCESS)
            return FAILURE;
 
        Dlist *cur = *rhead;
        while (cur) 
        { 
            Dlist *nx = cur->next; 
            free(cur); 
            cur = nx; 
        }

        *rhead = new_rhead;
        *rtail = new_rtail;
 
        cur = p_h;
        while (cur) 
        { 
            Dlist *nx = cur->next; 
            free(cur); 
            cur = nx; 
        }
    }
    while (*rhead && (*rhead)->data == 0 && (*rhead)->next != NULL)
    {
        Dlist *t = *rhead;
        *rhead = (*rhead)->next;
        (*rhead)->prev = NULL;
        free(t);
    }

    return SUCCESS;
}

// Function to divide two double linked lists
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,Dlist **rhead, Dlist **rtail)
{
    if (!head1 || !head2 || !rhead || !rtail) 
        return FAILURE;
    if (!*head1 || !*head2) 
        return FAILURE;

    /* Division by zero check */
    int zero = 1;
    for (Dlist *p = *head2; p; p = p->next)
        if (p->data != 0) 
        { 
            zero = 0; 
            break; 
        }
    if (zero) 
        return FAILURE;

    /* Working remainder = copy of dividend */
    Dlist *rem_h = NULL, *rem_t = NULL;
    if (copy_list(*head1, &rem_h, &rem_t) != SUCCESS) 
        return FAILURE;

    /* Quotient starts at [0] */
    Dlist *q_head = malloc(sizeof(Dlist));
    if (!q_head) 
    { 
        free_list(rem_h); 
        return FAILURE; 
    }
    q_head->data = 0;
    q_head->next = q_head->prev = NULL;
    Dlist *q_tail = q_head;

    /* Repeated subtraction */
    while (compare(head2, tail2, &rem_h, &rem_t) == SUCCESS)
    {
        Dlist *new_h = NULL, *new_t = NULL;
        if (sub(&rem_h, &rem_t, head2, tail2, &new_h, &new_t) != SUCCESS)
        {
            free_list(new_h);
            free_list(rem_h);
            free_list(q_head);
            return FAILURE;
        }
        free_list(rem_h);
        rem_h = new_h;
        rem_t = new_t;
 
        int carry = 1;
        Dlist *p = q_tail;
        while (p && carry)
        {
            int s = p->data + carry;
            p->data = s % 10;
            carry = s / 10;
            p = p->prev;
        }
        if (carry)
        {
            Dlist *n = malloc(sizeof(Dlist));
            if (!n) 
            { 
                free_list(rem_h); 
                free_list(q_head); 
                return FAILURE; 
            }
            n->data = carry;
            n->prev = NULL;
            n->next = q_head;
            q_head->prev = n;
            q_head = n;
        }
    }

    while (q_head && q_head->data == 0 && q_head->next)
    {
        Dlist *t = q_head;
        q_head = q_head->next;
        q_head->prev = NULL;
        free(t);
    }

    free_list(rem_h);
    *rhead = q_head;
    *rtail = q_tail;
    return SUCCESS;
}

// Function to free the memory allocated for a double linked list
void free_list(Dlist *head)
{
    while (head != NULL) 
    {
        Dlist *next = head->next;
        free(head);
        head = next;
    }
}
// Function to copy a double linked list
int copy_list(Dlist *src, Dlist **dest_head, Dlist **dest_tail)
{
    *dest_head = NULL;
    *dest_tail = NULL;

    while (src != NULL) {
        Dlist *node = malloc(sizeof *node);
        if (node == NULL) 
        {
            free_list(*dest_head);
            *dest_head = NULL;
            *dest_tail = NULL;
            return FAILURE;
        }
        node->data = src->data;
        node->next = NULL;
        node->prev = *dest_tail;

        if (*dest_tail != NULL)
            (*dest_tail)->next = node;
        else
            *dest_head = node;

        *dest_tail = node;
        src = src->next;
    }

    return SUCCESS;
}
 
// Function to compare two double linked lists
int compare(Dlist** head2,Dlist**tail2,Dlist**rhead,Dlist**rtail)
{
    Dlist*a=*head2;
    Dlist*b=*rhead;
    if (a == NULL && b == NULL) 
        return SUCCESS;
    if (a == NULL) 
        return SUCCESS;     
    if (b == NULL) 
        return FAILURE;
    while(a->next != NULL && a->data == 0)
        a=a->next;
    while(b->next != NULL && b->data == 0)
        b=b->next;
    Dlist* start_a=a;
    Dlist* start_b=b;
    int i=0;
    while(a != NULL)
    {
        i++;
        a=a->next;
    }
    int j=0;
    while(b != NULL)
    {
        j++;
        b=b->next;
    }
    if(i>j)
    {
        return FAILURE;
    }
    else if(i<j)
    {
        return SUCCESS;
    }
    a = start_a;
    b = start_b;
    while (a != NULL && b != NULL) 
    {
        if (a->data < b->data) 
            return SUCCESS;
        if (a->data > b->data) 
            return FAILURE;
        a = a->next;
        b = b->next;
    }
    return SUCCESS;
}
// Function to compare two double linked lists and return -1, 0, or 1 based on their values
int compare_lists(Dlist* head1, Dlist* head2)
{
    int len1 = 0, len2 = 0;
    Dlist* temp1 = head1;   
    Dlist* temp2 = head2;
    while (temp1 != NULL) 
    {
        len1++;
        temp1 = temp1->next;
    }
    while (temp2 != NULL) 
    {
        len2++;
        temp2 = temp2->next;
    }
    if (len1 < len2) 
        return -1;
    if (len1 > len2) 
        return 1;
    if (len1 == len2)
      return 0;  
    while (head1 != NULL && head2 != NULL) 
    {
        if (head1->data < head2->data) 
            return -1; 
        if (head1->data > head2->data) 
            return 1;  
        head1 = head1->next;
        head2 = head2->next;
    }
    if (head1 == NULL && head2 == NULL) 
        return 0;  
    if (head1 == NULL) 
        return -1; 
    return 1;  
}