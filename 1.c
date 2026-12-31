// Hotel Room Booking System (simple version)
#include <stdio.h>

#define TOTAL_ROOMS 10
#define PRICE 2000      // price per night

struct Booking {
    int room;
    char name[30];
    int checkin;        // day of the month (1-30)
    int checkout;
};

struct Booking b[50];
int count = 0;

// returns 1 if room is free for the given days, 0 if already booked
int isFree(int room, int in, int out) {
    int i;
    for (i = 0; i < count; i++) {
        if (b[i].room == room) {
            if (in < b[i].checkout && out > b[i].checkin) {
                return 0;
            }
        }
    }
    return 1;
}

void checkAvailability() {
    int in, out, i, found = 0;

    printf("Enter check-in day (1-30): ");
    scanf("%d", &in);
    printf("Enter check-out day (1-30): ");
    scanf("%d", &out);

    if (in < 1 || out > 30 || in >= out) {
        printf("Invalid dates!\n");
        return;
    }

    printf("\nAvailable rooms:\n");
    for (i = 1; i <= TOTAL_ROOMS; i++) {
        if (isFree(100 + i, in, out)) {
            printf("Room %d\n", 100 + i);
            found = 1;
        }
    }
    if (found == 0) {
        printf("No rooms available for these days.\n");
    }
}

void bookRoom() {
    int room, in, out;

    if (count == 50) {
        printf("Booking list is full!\n");
        return;
    }

    printf("Enter room number (101-110): ");
    scanf("%d", &room);
    if (room < 101 || room > 100 + TOTAL_ROOMS) {
        printf("Room does not exist!\n");
        return;
    }

    printf("Enter check-in day (1-30): ");
    scanf("%d", &in);
    printf("Enter check-out day (1-30): ");
    scanf("%d", &out);
    if (in < 1 || out > 30 || in >= out) {
        printf("Invalid dates!\n");
        return;
    }

    if (isFree(room, in, out) == 0) {
        printf("Sorry, room %d is already booked for these days.\n", room);
        return;
    }

    printf("Enter your name: ");
    scanf("%s", b[count].name);
    b[count].room = room;
    b[count].checkin = in;
    b[count].checkout = out;

    printf("\nBooking successful!\n");
    printf("Total bill = Rs. %d\n", (out - in) * PRICE);
    count++;
}

void showBookings() {
    int i;
    if (count == 0) {
        printf("No bookings yet.\n");
        return;
    }
    printf("\nRoom\tName\t\tCheck-in\tCheck-out\n");
    for (i = 0; i < count; i++) {
        printf("%d\t%s\t\t%d\t\t%d\n", b[i].room, b[i].name, b[i].checkin, b[i].checkout);
    }
}

int main() {
    int choice;

    do {
        printf("\n--- HOTEL ROOM BOOKING ---\n");
        printf("1. Check availability\n");
        printf("2. Book a room\n");
        printf("3. Show bookings\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Please enter numbers only. Exiting...\n");
            break;
        }

        if (choice == 1) checkAvailability();
        else if (choice == 2) bookRoom();
        else if (choice == 3) showBookings();
        else if (choice == 4) printf("Thank you!\n");
        else printf("Wrong choice!\n");
    } while (choice != 4);

    return 0;
}