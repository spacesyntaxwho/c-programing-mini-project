#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 20
#define MAX_STAFF 10
#define MAX_BOOKINGS 20
#define MAX_TASKS 20

struct Room {
    int roomNumber;
    int isBooked;
};

struct Staff {
    int staffId;
    char name[30];
};

struct Booking {
    int roomNumber;
    char guestName[30];
};

struct Task {
    int staffId;
    char task[50];
    char status[20];
};

struct Room rooms[MAX_ROOMS];
struct Staff staff[MAX_STAFF];
struct Booking bookings[MAX_BOOKINGS];
struct Task tasks[MAX_TASKS];

int roomCount = 0;
int staffCount = 0;
int bookingCount = 0;
int taskCount = 0;

void addRoom();
void viewRooms();
void bookRoom();
void viewBookings();
void cancelBooking();
void addStaff();
void viewStaff();
void assignTask();
void viewTasks();
void updateTaskStatus();

int main() {
    int choice;

    while (1) {
        printf("\n=============================================\n");
        printf("        HOTEL MANAGEMENT SYSTEM (OWNER)\n");
        printf("=============================================\n");
        printf("1. Add Room\n");
        printf("2. View All Rooms\n");
        printf("3. Book Room\n");
        printf("4. View All Bookings\n");
        printf("5. Cancel Booking\n");
        printf("6. Add Staff\n");
        printf("7. View All Staff\n");
        printf("8. Assign Task to Staff\n");
        printf("9. View All Tasks\n");
        printf("10. Update Task Status\n");
        printf("11. Exit\n");
        printf("=============================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addRoom(); break;
            case 2: viewRooms(); break;
            case 3: bookRoom(); break;
            case 4: viewBookings(); break;
            case 5: cancelBooking(); break;
            case 6: addStaff(); break;
            case 7: viewStaff(); break;
            case 8: assignTask(); break;
            case 9: viewTasks(); break;
            case 10: updateTaskStatus(); break;
            case 11:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

void addRoom() {
    if (roomCount >= MAX_ROOMS) {
        printf("Room limit reached!\n");
        return;
    }

    printf("Enter room number: ");
    scanf("%d", &rooms[roomCount].roomNumber);

    rooms[roomCount].isBooked = 0;
    roomCount++;

    printf("Room added successfully.\n");
}

void viewRooms() {
    int i;

    if (roomCount == 0) {
        printf("No rooms available.\n");
        return;
    }

    for (i = 0; i < roomCount; i++) {
        printf("Room %d - %s\n",
               rooms[i].roomNumber,
               rooms[i].isBooked ? "Booked" : "Available");
    }
}

void bookRoom() {
    int roomNo, i;
    char name[30];

    printf("Enter room number to book: ");
    scanf("%d", &roomNo);

    for (i = 0; i < roomCount; i++) {
        if (rooms[i].roomNumber == roomNo && rooms[i].isBooked == 0) {

            printf("Enter guest name: ");
            scanf("%s", name);

            rooms[i].isBooked = 1;
            bookings[bookingCount].roomNumber = roomNo;
            strcpy(bookings[bookingCount].guestName, name);
            bookingCount++;

            printf("Room booked successfully.\n");
            return;
        }
    }

    printf("Room not available.\n");
}

void viewBookings() {
    int i;

    if (bookingCount == 0) {
        printf("No bookings found.\n");
        return;
    }

    for (i = 0; i < bookingCount; i++) {
        printf("Room %d booked by %s\n",
               bookings[i].roomNumber,
               bookings[i].guestName);
    }
}

void cancelBooking() {
    int roomNo, i, j;

    printf("Enter room number to cancel booking: ");
    scanf("%d", &roomNo);

    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].roomNumber == roomNo) {

            for (j = 0; j < roomCount; j++) {
                if (rooms[j].roomNumber == roomNo) {
                    rooms[j].isBooked = 0;
                }
            }

            for (j = i; j < bookingCount - 1; j++) {
                bookings[j] = bookings[j + 1];
            }

            bookingCount--;
            printf("Booking cancelled successfully.\n");
            return;
        }
    }

    printf("Booking not found.\n");
}

void addStaff() {
    if (staffCount >= MAX_STAFF) {
        printf("Staff limit reached!\n");
        return;
    }

    printf("Enter staff ID: ");
    scanf("%d", &staff[staffCount].staffId);

    printf("Enter staff name: ");
    scanf("%s", staff[staffCount].name);

    staffCount++;
    printf("Staff added successfully.\n");
}

void viewStaff() {
    int i;

    if (staffCount == 0) {
        printf("No staff available.\n");
        return;
    }

    for (i = 0; i < staffCount; i++) {
        printf("ID: %d | Name: %s\n",
               staff[i].staffId,
               staff[i].name);
    }
}

void assignTask() {
    if (taskCount >= MAX_TASKS) {
        printf("Task limit reached!\n");
        return;
    }

    printf("Enter staff ID: ");
    scanf("%d", &tasks[taskCount].staffId);

    printf("Enter task: ");
    scanf("%s", tasks[taskCount].task);

    strcpy(tasks[taskCount].status, "Pending");
    taskCount++;

    printf("Task assigned successfully.\n");
}

void viewTasks() {
    int i;

    if (taskCount == 0) {
        printf("No tasks available.\n");
        return;
    }

    for (i = 0; i < taskCount; i++) {
        printf("Staff ID: %d | Task: %s | Status: %s\n",
               tasks[i].staffId,
               tasks[i].task,
               tasks[i].status);
    }
}

void updateTaskStatus() {
    int id, i;

    printf("Enter staff ID to update task: ");
    scanf("%d", &id);

    for (i = 0; i < taskCount; i++) {
        if (tasks[i].staffId == id) {
            printf("Enter new status (Done/Pending): ");
            scanf("%s", tasks[i].status);
            printf("Task status updated.\n");
            return;
        }
    }

    printf("Task not found.\n");
}
