# c-programing-mini-project
#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 50

struct Room {
    int roomNo;
    int isBooked;     // 0 = Available, 1 = Booked
    float price;
    char customerName[50];
};

struct Room hotel[MAX_ROOMS];
int roomCount = 0;

/* Function declarations */
void addRoom();
void displayRooms();
void bookRoom();
void checkoutRoom();
void calculateRevenue();

int main() {
    int choice;

    while (1) {
        printf("\n===== HOTEL MANAGEMENT SYSTEM =====\n");
        printf("1. Add Room\n");
        printf("2. View All Rooms\n");
        printf("3. Book Room\n");
        printf("4. Checkout Room\n");
        printf("5. Calculate Total Revenue\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addRoom(); break;
            case 2: displayRooms(); break;
            case 3: bookRoom(); break;
            case 4: checkoutRoom(); break;
            case 5: calculateRevenue(); break;
            case 6: 
                printf("Exiting system...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}

/* Add new room */
void addRoom() {
    if (roomCount >= MAX_ROOMS) {
        printf("Room limit reached!\n");
        return;
    }

    printf("Enter room number: ");
    scanf("%d", &hotel[roomCount].roomNo);

    printf("Enter room price per day: ");
    scanf("%f", &hotel[roomCount].price);

    hotel[roomCount].isBooked = 0;
    strcpy(hotel[roomCount].customerName, "None");

    roomCount++;
    printf("Room added successfully.\n");
}

/* Display all rooms */
void displayRooms() {
    if (roomCount == 0) {
        printf("No rooms available.\n");
        return;
    }

    printf("\nRoom No\tPrice\tStatus\t\tCustomer\n");
    for (int i = 0; i < roomCount; i++) {
        printf("%d\t%.2f\t%s\t%s\n",
            hotel[i].roomNo,
            hotel[i].price,
            hotel[i].isBooked ? "Booked" : "Available",
            hotel[i].customerName);
    }
}

/* Book a room */
void bookRoom() {
    int roomNo;
    printf("Enter room number to book: ");
    scanf("%d", &roomNo);

    for (int i = 0; i < roomCount; i++) {
        if (hotel[i].roomNo == roomNo) {
            if (hotel[i].isBooked) {
                printf("Room already booked!\n");
                return;
            }
            printf("Enter customer name: ");
            scanf(" %[^\n]", hotel[i].customerName);
            hotel[i].isBooked = 1;
            printf("Room booked successfully.\n");
            return;
        }
    }
    printf("Room not found.\n");
}

/* Checkout room */
void checkoutRoom() {
    int roomNo;
    printf("Enter room number for checkout: ");
    scanf("%d", &roomNo);

    for (int i = 0; i < roomCount; i++) {
        if (hotel[i].roomNo == roomNo) {
            if (!hotel[i].isBooked) {
                printf("Room is already vacant.\n");
                return;
            }
            hotel[i].isBooked = 0;
            strcpy(hotel[i].customerName, "None");
            printf("Checkout successful.\n");
            return;
        }
    }
    printf("Room not found.\n");
}

/* Calculate revenue */
void calculateRevenue() {
    float total = 0;
    for (int i = 0; i < roomCount; i++) {
        if (hotel[i].isBooked) {
            total += hotel[i].price;
        }
    }
    printf("Total current revenue (per day): %.2f\n", total);
}
