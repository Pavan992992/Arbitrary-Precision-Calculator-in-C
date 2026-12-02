./apc	: main.o dlist.o
	gcc main.o dlist.o -o ./apc
main.o : main.c 
	gcc -c main.c
dlist.o : dlist.c
	gcc -c dlist.c