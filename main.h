#ifndef MAIN
#define MAIN

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define FAILURE -1
#define SUCCESS -2

typedef struct double_link
{
    int data;
    struct double_link *next;
    struct double_link*prev;
}Dlist;

// Function prototypes

int creat_node(Dlist** head,Dlist **tail,char* data[],int f_minus_op);
void print_list(Dlist *head,Dlist*tail);
int add(Dlist** head1,Dlist** tail1,Dlist** head2,Dlist** tail2,Dlist** rhead,Dlist** rtail);
int sub(Dlist** head1,Dlist** tail1,Dlist** head2,Dlist** tail2,Dlist** rhead,Dlist** rtail);
int mul(Dlist** head1,Dlist** tail1,Dlist** head2,Dlist** tail2,Dlist** rhead,Dlist**rtail); 
int division(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **rhead, Dlist **rtail);
void print_list_wo_c(Dlist *head,Dlist*tail);
int compare(Dlist** head2,Dlist**tail2,Dlist**rhead,Dlist**rtail);
void free_list(Dlist *head);
int copy_list(Dlist *src, Dlist **dest_head, Dlist **dest_tail);
char operation(char op,int f_minus_op1,int f_minus_op2);
int compare_lists(Dlist* head1, Dlist* head2);

#endif