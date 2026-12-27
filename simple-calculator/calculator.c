#include <stdio.h>

/**
 * main - Entry point for the simple calculator program
 *
 * Return: Always 0.
 */
int main(void)
{
	int choice;
	int a;
	int b;

	while (1)
	{
		printf("Simple Calculator\n");
		printf("1) Add\n");
		printf("2) Subtract\n");
		printf("3) Multiply\n");
		printf("4) Divide\n");
		printf("0) Quit\n");
		printf("Choice: ");
		if (scanf("%d", &choice) != 1)
		{
			break;
		}
		if (choice == 0)
		{
			printf("Bye!\n");
			break;
		}
		if (choice == 1)
		{
			printf("A: ");
			scanf("%d", &a);
			printf("B: ");
			scanf("%d", &b);
			printf("Result: %d\n", a + b);
		}
		else if (choice == 2)
		{	
    		printf("A: ");
    		scanf("%d", &a);
    		printf("B: ");
    		scanf("%d", &b);
    		printf("Result: %d\n", a - b);
		}	
		else if (choice == 3)
                {
                printf("A: ");
                scanf("%d", &a);
                printf("B: ");
                scanf("%d", &b);
                printf("Result: %d\n", a * b);
                }
		else if (choice == 4)
                {
                printf("A: ");
                scanf("%d", &a);
                printf("B: ");
                scanf("%d", &b);
		if(b == 0 )
		{
		printf("Error: division by zero");
		}
		else
                printf("Result: %d\n", a / b);
                }		
		else if (choice < 0 || choice > 4)
		{
			printf("Invalid choice");
		}
	}
	return (0);
}
