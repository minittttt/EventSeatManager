#include <stdio.h>
#include <string.h>

#define MAX_SEATS 5
#define MAX_USERS 50
#define NAME_LEN 30

// ---------- Global Data Structures ----------
char seats[MAX_SEATS][NAME_LEN];      // Array for seat allocation
char waitlist[MAX_USERS][NAME_LEN];   // Queue
int front = 0, rear = 0;

char undoAction[100][NAME_LEN];       // Stack for actions
int undoTop = -1;


// ---------- Push to Undo Stack ----------
void pushUndo(char action[]) {
    strcpy(undoAction[++undoTop], action);
}

// ---------- Pop from Undo Stack ----------
void popUndo(char* output) {
    if (undoTop >= 0)
        strcpy(output, undoAction[undoTop--]);
    else
        strcpy(output, "none");
}

// ---------- Add to Waitlist (Queue) ----------
void addToWaitlist(char user[]) {
    strcpy(waitlist[rear++], user);
}

// ---------- Remove from Waitlist ----------
void removeFromWaitlist(char* user) {
    if (front < rear)
        strcpy(user, waitlist[front++]);
    else
        strcpy(user, "none");
}


// ---------- Book Seat ----------
void bookSeat(char user[]) {
    for (int i = 0; i < MAX_SEATS; i++) {
        if (strcmp(seats[i], "empty") == 0) {
            strcpy(seats[i], user);

            char action[NAME_LEN + 10];
            sprintf(action, "book-%s-%d", user, i);
            pushUndo(action);

            printf("Seat %d booked for %s.\n", i + 1, user);
            return;
        }
    }

    addToWaitlist(user);
    char action[NAME_LEN + 10];
    sprintf(action, "wait-%s", user);
    pushUndo(action);

    printf("No seat available. %s added to waitlist.\n", user);
}


// ---------- Cancel Seat ----------
void cancelSeat(char user[]) {
    for (int i = 0; i < MAX_SEATS; i++) {
        if (strcmp(seats[i], user) == 0) {
            strcpy(seats[i], "empty");

            char action[NAME_LEN + 10];
            sprintf(action, "cancel-%s-%d", user, i);
            pushUndo(action);

            printf("Seat cancelled for %s.\n", user);

            char nextUser[NAME_LEN];
            removeFromWaitlist(nextUser);

            if (strcmp(nextUser, "none") != 0) {
                strcpy(seats[i], nextUser);
                printf("Seat reassigned to %s from waitlist.\n", nextUser);
            }
            return;
        }
    }
    printf("%s does not have a booking.\n", user);
}


// ---------- Undo Last Action ----------
void undo() {
    char last[100];
    popUndo(last);

    if (strcmp(last, "none") == 0) {
        printf("Nothing to undo.\n");
        return;
    }

    char type[10], user[NAME_LEN];
    int index;

    if (sscanf(last, "book-%[^-]-%d", user, &index) == 2) {
        strcpy(seats[index], "empty");
        printf("Undo: booking of %s removed.\n", user);
    }
    else if (sscanf(last, "wait-%s", user) == 1) {
        if (rear > front && strcmp(waitlist[rear - 1], user) == 0)
            rear--;
        printf("Undo: %s removed from waitlist.\n", user);
    }
    else if (sscanf(last, "cancel-%[^-]-%d", user, &index) == 2) {
        strcpy(seats[index], user);
        printf("Undo: cancellation of %s reversed.\n", user);
    }
}


// ---------- Show Current Status ----------
void showStatus() {
    printf("\nSeat Status:\n");
    for (int i = 0; i < MAX_SEATS; i++)
        printf("Seat %d: %s\n", i + 1, seats[i]);

    printf("\nWaitlist:\n");
    if (front == rear)
        printf("None\n");
    else
        for (int i = front; i < rear; i++)
            printf("%s ", waitlist[i]);

    printf("\n------------------------------\n");
}


// ---------- Main Program ----------
int main() {
    // Initialize all seats to empty
    for (int i = 0; i < MAX_SEATS; i++)
        strcpy(seats[i], "empty");

    int choice;
    char name[NAME_LEN];

    while (1) {
        printf("\n--- Event Seat Manager ---\n");
        printf("1. Book Seat\n2. Cancel Seat\n3. Undo\n4. Show Status\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", name);
                bookSeat(name);
                break;

            case 2:
                printf("Enter name: ");
                scanf("%s", name);
                cancelSeat(name);
                break;

            case 3:
                undo();
                break;

            case 4:
                showStatus();
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }
}
