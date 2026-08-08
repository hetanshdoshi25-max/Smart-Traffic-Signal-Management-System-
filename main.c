#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 4

/* ================= CIRCULAR QUEUE ================= */

char *road[MAX] = {"North", "East", "South", "West"};

int front = 0;
int rear = MAX - 1;


/* ================= STACK ================= */

char *stack[MAX];
int top = -1;


/* ================= LINKED LIST ================= */

struct node
{
    int vehicleId;
    char roadName[20];
    char vehicleType[20];
    struct node *next;
};

struct node *head = NULL;


/* ================= FUNCTION 1 ================= */
/* Display the current traffic signal */

void displaySignal()
{
    printf("\n========== TRAFFIC SIGNAL ==========\n\n");

    for(int i = 0; i < MAX; i++)
    {
        if(i == front)
            printf("%-10s : GREEN\n", road[i]);
        else
            printf("%-10s : RED\n", road[i]);
    }
}


/* ================= STACK PUSH ================= */
/* Store the previous green signal */

void push(char *r)
{
    if(top < MAX - 1)
    {
        stack[++top] = r;
    }
    else
    {
        printf("\nSignal history is full!\n");
    }
}


/* ================= FUNCTION 2 ================= */
/* Change the current green signal */

void changeSignal()
{
    push(road[front]);

    char *temp = road[front];

    front = (front + 1) % MAX;

    rear = (rear + 1) % MAX;

    road[rear] = temp;

    printf("\nSignal changed successfully.\n");
}


/* ================= FUNCTION 3 ================= */
/* Check whether Stack is empty */

int isEmpty()
{
    if(top == -1)
        return 1;
    else
        return 0;
}


/* ================= FUNCTION 4 ================= */
/* Display previous signal history */

void displayHistory()
{
    if(isEmpty())
    {
        printf("\nNo Signal History!\n");
        return;
    }

    printf("\n========== SIGNAL HISTORY ==========\n\n");

    for(int i = top; i >= 0; i--)
    {
        printf("%s\n", stack[i]);
    }
}


/* ================= FUNCTION 5 ================= */
/* Create a new vehicle record */

void createVehicleRecord(int id, char roadName[], char vehicleType[])
{
    struct node *newNode;
    struct node *temp;

    newNode = (struct node *)malloc(sizeof(struct node));

    if(newNode == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }

    newNode->vehicleId = id;

    strcpy(newNode->roadName, roadName);
    strcpy(newNode->vehicleType, vehicleType);

    newNode->next = NULL;

    if(head == NULL)
    {
        head = newNode;
    }
    else
    {
        temp = head;


        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    printf("\nVehicle record added successfully.\n");
}


/* ================= FUNCTION 6 ================= */
/* Display all vehicle records */

void displayVehicleRecords()
{
    struct node *temp = head;

    if(head == NULL)
    {
        printf("\nNo Vehicle Records Available!\n");
        return;
    }

    printf("\n========== VEHICLE RECORDS ==========\n\n");

    while(temp != NULL)
    {
        printf("Vehicle ID   : %d\n", temp->vehicleId);
        printf("Road         : %s\n", temp->roadName);
        printf("Vehicle Type : %s\n\n", temp->vehicleType);

        temp = temp->next;
    }
}


/* ================= MAIN ================= */

int main()
{
    int choice;
    int id;

    char roadName[20];
    char vehicleType[20];

    do
    {
        printf("\n========================================\n");
        printf(" SMART TRAFFIC SIGNAL MANAGEMENT SYSTEM\n");
        printf("========================================\n");

        printf("1. Display Traffic Signal\n");
        printf("2. Change Traffic Signal\n");
        printf("3. Display Signal History\n");
        printf("4. Add Vehicle Record\n");
        printf("5. Display Vehicle Records\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");

        if(scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            while(getchar() != '\n');

            continue;
        }

        switch(choice)
        {
            case 1:

                displaySignal();

                break;


            case 2:

                changeSignal();

                displaySignal();

                break;


            case 3:

                displayHistory();

                break;


            case 4:

                printf("\nEnter Vehicle ID: ");
                scanf("%d", &id);

                printf("Enter Road Name: ");
                scanf("%19s", roadName);

                printf("Enter Vehicle Type: ");
                scanf("%19s", vehicleType);

                createVehicleRecord(id, roadName, vehicleType);

                break;


            case 5:

                displayVehicleRecords();

                break;


            case 6:

                printf("\nExiting Smart Traffic Signal Management System...\n");

                break;


            default:

                printf("\nInvalid choice! Please select 1 to 6.\n");
        }

    } while(choice != 6);


    return 0;
}