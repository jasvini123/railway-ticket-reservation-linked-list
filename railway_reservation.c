#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char name[50];
    int age;
    int trainNumber;
    int seatNumber;
    struct Node *next;
};

struct Node *head = NULL;

void bookTicket() {
    struct Node *newNode, *temp;
    newNode = (struct Node *)malloc(sizeof(struct Node));

    printf("Enter Passenger Name: ");
    getchar();
    fgets(newNode->name, sizeof(newNode->name), stdin);
    newNode->name[strcspn(newNode->name, "\n")] = 0;

    printf("Enter Age: ");
    scanf("%d", &newNode->age);

    printf("Enter Train Number: ");
    scanf("%d", &newNode->trainNumber);

    printf("Enter Seat Number: ");
    scanf("%d", &newNode->seatNumber);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }

    printf("Ticket Booked Successfully for %s!\n", newNode->name);
}

void viewBookings() {
    struct Node *temp = head;

    if (head == NULL) {
        printf("No bookings yet!\n");
        return;
    }

    printf("\n--- Booking Details ---\n");
    while (temp != NULL) {
        printf("Name: %s | Age: %d | Train: %d | Seat: %d\n",
               temp->name, temp->age, temp->trainNumber, temp->seatNumber);
        temp = temp->next;
    }
}

void cancelTicket() {
    struct Node *temp = head, *prev = NULL;
    int seat;

    if (head == NULL) {
        printf("No bookings to cancel!\n");
        return;
    }

    printf("Enter Seat Number to Cancel: ");
    scanf("%d", &seat);

    while (temp != NULL && temp->seatNumber != seat) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Seat not found!\n");
        return;
    }

    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);
    printf("Booking with Seat Number %d canceled successfully!\n", seat);
}

int main() {
    int choice;

    while (1) {
        printf("\n--- Railway Reservation System ---\n");
        printf("1. Book Ticket\n");
        printf("2. View Bookings\n");
        printf("3. Cancel Ticket\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookTicket();
                break;
            case 2:
                viewBookings();
                break;
            case 3:
                cancelTicket();
                break;
            case 4:
                printf("Thank you for using the Railway Reservation System!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
