// gcc -g hi.c -o hi.exe
#include <stdio.h>
#define MAX 5

void push(int *top, int stack[], int ele)
{
    if (*top == MAX - 1)
    {
        printf("Stack Oveflow");
        return;
    }
    stack[++(*top)] = ele;
    printf("Pushed %d to the stack", ele);
}

void pop(int *top, int stack[])
{
    if (*top == -1)
    {
        printf("Stack Underflow");
        return;
    }
    printf("Poped %d from the stack", stack[(*top)--]);
}

void display(int top, int stack[])
{
    if (top == -1)
    {
        printf("Stack is Empty");
        return;
    }

    for (int i = 0; i <= top; i++)
    {
        printf("%d ", stack[i]);
    }
}

int main(void)
{
    int stack[MAX], top = -1, choice,ele;

    while (1)
    {
        printf("\n== Options ==\n");
        printf("1.Push\n");
        printf("2.Pop\n");
        printf("3.Display\n");
        printf("4.Exit\n");
        printf("Enter a choice : ");

        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter a element to push : ");
                scanf("%d", &ele);
                push(&top, stack, ele);
                break;
            case 2:
                pop(&top, stack);
                break;
            case 3:
                display(top, stack);
                break;
            case 4:
                return 0;
            default:
                printf("Invalid case");
        }
    }
    return 0;
}