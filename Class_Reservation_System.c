#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ROOMS 50 // to set how many classroom can be accept
#define MAX_SLOTS 10
#define MAX_RESERVATIONS 200
#define MAX_FEEDBACKS 100
#define MAX_FEEDBACKS_LENGTH 1000

// ------------------------------- Time Slots -------------------------------
const char *timeSlots[] =
    {
        "08:00-09:00", "09:00-10:00", "10:00-11:00", "11:00-12:00",
        "12:00-13:00", "13:00-14:00", "14:00-15:00", "15:00-16:00",
        "16:00-17:00", "17:00-18:00"};

// ------------------------------- FCI Classroom List -------------------------------
char *fci_block_a_rooms_list[] =
    {
        "CQMX0001", "CQAR0001", "CQAR0002", "CQAR0003", "CQAR0004", "CQAR0005", "CQAR0006",
        "CQAR1001", "CQAR1002", "CQAR1003", "CQAR1004", "CQAR1005", "CQAR1006", "CQAR1007", "CQAR1008", "CQAR1009",
        "CQAR2002", "CQAR2003", "CQAR2004", "CQAR2005", "CQAR2006", "CQAR2007",
        "CQAR3002", "CQAR3003", "CQAR3004", "CQAR3005", "CQAR3006", "CQAR3007",
        "CQAR4001", "CQAR4002", "CQAR4003", "CQAR4004", "CQAR4005"};
int fci_block_a_roomCount = 33;

char *fci_block_c_rooms_list[] =
    {
        "CQCR2001", "CQCR2002", "CQCR2003", "CQCR2004",
        "CQCR3001", "CQCR3002", "CQCR3003", "CQCR3004"};
int fci_block_c_roomCount = 8;

// ------------------------------- FOM Classroom List -------------------------------
char *fom_block_a_rooms_list[] =
    {
        // Block A - Level 1
        "CRAR1001", "CRAR1002", "CRAR1003", "CRAR1004", "CRAR1005", "CRAR1006", "CRAR1007", "CRAR1008",
        // Block A - Level 2
        "CRAR2001", "CRAR2002", "CRAR2003", "CRAR2004", "CRAR2005", "CRAR2006", "CRAR2007", "CRAR2008",
        // Block A - Level 3
        "CRAR3001", "CRAR3002", "CRAR3003", "CRAR3004", "CRAR3005", "CRAR3006", "CRAR3007", "CRAR3008"};
int fom_block_a_roomCount = 24;

char *fom_block_c_rooms_list[] =
    {
        // Block C - Level 1
        "CRCX0001",
        "CRCR1001", "CRCR1002", "CRCR1003"};
int fom_block_c_roomCount = 4;

// ------------------------------- FAIE Classroom List -------------------------------
char *faie_class_list[] =
    {
        // Level 1
        "CLAR1001", "CLAR1002", "CLAR1004", "CLAR1007", "CLAR1009",
        // Level 2
        "CLAR2002", "CLAR2004", "CLAR2005", "CLAR2006", "CLAR2007",
        // Level 3
        "CLAR3002", "CLAR3005", "CLAR3006", "CLAR3007", "CLAR3009",
        // Level 4
        "CLAR4020", "CLAR4021", "CLAR4022", "CLAR4025"};
int faie_roomCount = 19;

// ------------------------------- CLC Classroom List -------------------------------
char *clc_class_list[] =
    {
        "CNMX0001", "CNMX1001", "CNMX1002", "CNMX1003", "CNMX1004", "CNMX1005"};
int clc_roomCount = 6;

// ------------------------------- FCM Classroom List -------------------------------
char *fcm_block_a_rooms_list[] =
    {
        // Block A - Level G
        "CJAR0001", "CJAR0002",
        // Block A - Level 1
        "Studio X", "Studio 1", "Studio 2", "CJAR2003", "CJAR2004", "CJAR2005", "Post Production Lab 1", "Post Production Lab 2",
        // Block A - Level 2
        "CJAR3002", "CJAR3003", "CJAR3007", "CJAR3008",
        // Block A - Level 3
        "CJAR4002", "CJAR4003", "CJAR4004", "CJAR4005"};
int fcm_block_a_roomCount = 18;

char *fcm_block_c_rooms_list[] =
    {
        // Block C - Level 1
        "CJCR2009", "CJCR2009A", "CJCR2010",
        // Block C - Level 2
        "CJCR3010",
        // Block C - Level 3
        "CJCR4006", "CJCR4007"};
int fcm_block_c_roomCount = 6;

char *fcm_block_d_rooms_list[] =
    {
        // Block D - Level 2
        "Classroom A", "Classroom B", "Screening Room A", "Screening Room B",
        // Block D - Level 3
        "CJDR4016", "CJDR4017", "CJDR4018", "External Meeting Room"};
int fcm_block_d_roomCount = 8;

// ------------------------------- Global Variable -------------------------------
char reservations[MAX_RESERVATIONS][200];
int reservationCount = 0;

char feedbacks[MAX_FEEDBACKS][MAX_FEEDBACKS_LENGTH];
int feedbackCount = 0;

// ------------------------------- Function Prototype -------------------------------
void make_reservation_menu();
void fci_block_menu();
void fci_block_a_rooms();
void fci_block_c_rooms();
void fom_block_menu();
void fom_block_a_rooms();
void fom_block_c_rooms();
void faie_rooms();
void clc_rooms();
void fcm_block_menu();
void fcm_block_a_menu();
void fcm_block_c_menu();
void fcm_block_d_menu();
void view_reservations();
void cancel_reservation();
void give_feedback();
void view_feedback();
int getRoomIndex(const char *roomID, char *roomList[], int roomCount);
int is_already_booked(const char *roomID, const char *timeSlot);
void view_slots(const char *roomID, char *roomList[], int roomCount);

int main()
{
    // ------------------------------- Function to diplay home menu -------------------------------
    char display_menu_choice;

    while (1)
    {
        printf("\n");
        printf("==============================\n");
        printf("   Welcome to MMU Cyberjaya\n");
        printf(" Classroom Reservation System\n");
        printf("==============================\n");
        printf("1. Make Reservation\n");
        printf("2. View Reservation\n");
        printf("3. Cancel Reservation\n");
        printf("4. Make Feedback\n");
        printf("5. View Feedback\n");
        printf("6. Exit\n");
        printf("==============================\n");
        printf("Enter Your Choice (1-6): ");
        scanf(" %s", &display_menu_choice); // space before %c for skip space/enter

        switch (display_menu_choice)
        {
        case '1':
            make_reservation_menu();
            break;
        case '2':
            view_reservations();
            break;
        case '3':
            cancel_reservation();
            break;
        case '4':
            give_feedback();
            break;
        case '5':
            view_feedback();
            break;
        case '6':
            printf("Thank You for Using Our System. Have A Nice Day.\n");
            return 0; // end function
            break;
        default:
            printf("Invalid option. Please Choose Again (1-6).\n");
        }
    }
}

// ------------------------------- Display Faculty Block Menu -------------------------------
void make_reservation_menu()
{
    char faculty_choice;

    while (1)
    {
        printf("\n");
        printf("======================================================\n");
        printf(" Make Reservations - Faculty Block\n");
        printf("======================================================\n");
        printf("1. Faculty of Computing and Informatics\n");
        printf("2. Faculty of Management\n");
        printf("3. Faculty of Artificial Intelligence and Engineering\n");
        printf("4. Faculty of Creative Multimedia\n");
        printf("5. Central Lecture Complex\n");
        printf("0. Return to Main Menu\n");
        printf("======================================================\n");
        printf("Enter Your Choice (0-5): ");
        scanf(" %s", &faculty_choice);

        // call function to show reservations for this faculty
        switch (faculty_choice)
        {
        case '1':
            printf("You selected Faculty of Computing and Informatics.\n");
            fci_block_menu();
            break;
        case '2':
            printf("You selected Faculty of Management.\n");
            fom_block_menu();
            break;
        case '3':
            printf("You selected Faculty of Artificial Intelligence and Engineering.\n");
            faie_rooms();
            break;
        case '4':
            printf("You selected Faculty of Creative Multimedia.\n");
            fcm_block_menu();
            break;
        case '5':
            printf("You selected Central Lecture Complex.\n");
            clc_rooms();
            break;
        case '0':
            return; // exit this funtion
        default:
            printf("Invalid option. Please Choose Again (0-5).\n");
        };
    };
};

// ------------------------------- FCI Block Selection Menu -------------------------------
void fci_block_menu()
{
    char fci_block_choice;
    while (1)
    {
        printf("\n");
        printf("======================================\n");
        printf(" Faculty of Computing and Informatics\n");
        printf("======================================\n");
        printf("1. Block A\n");
        printf("2. Block C\n");
        printf("0. Return to Faculty Menu\n");
        printf("======================================\n");
        printf("Enter Your Choice (0-2): ");
        scanf(" %c", &fci_block_choice);
        switch (fci_block_choice)
        {
        case '1':
            // show reservations FCI Block A here
            printf("You selected Block A under FCI.\n");
            fci_block_a_rooms();
            break;
        case '2':
            // show reservations FCI Block C here
            printf("You selected Block C under FCI.\n");
            fci_block_c_rooms();
            break;
        case '0':
            return;
        default:
            printf("Invalid option. Please Choose Again (0-2).\n");
        }
    };
}

//------------------------------- FCI Block A Menu -------------------------------
void fci_block_a_rooms()
{
    char class_choice[20];
    while (1)
    {
        printf("\n");
        printf("=======================================\n");
        printf(" Block A - Classroom List\n");
        printf("=======================================\n");
        printf("%-10s|%-25s\n", "Level", "Room ID");
        printf("---------------------------------------\n");
        printf("%-10s|%-25s\n", "G", "CQMX0001, CQAR0001 - 0006");
        printf("%-10s|%-25s\n", "1", "CQAR1001 - 1009");
        printf("%-10s|%-25s\n", "2", "CQAR2002 - 2007");
        printf("%-10s|%-25s\n", "3", "CQAR3002 - 3007");
        printf("%-10s|%-25s\n", "4", "CQAR4001 - 4005");
        printf("=======================================\n");
        printf("Enter Your Classroom (E.g: CQAR0001): ");
        scanf(" %s", class_choice);

        int roomIndex = getRoomIndex(class_choice, fci_block_a_rooms_list, fci_block_a_roomCount);
        if (roomIndex == -1)
        {
            printf("Invalid Classroom Code, Please Type Again.\n");
            continue;
        }

        view_slots(class_choice, fci_block_a_rooms_list, fci_block_a_roomCount);
        return;
    }
};

//------------------------------- FCI Block C Menu -------------------------------
void fci_block_c_rooms()
{
    char class_choice[20];
    while (1)
    {
        printf("\n");
        printf("=======================================\n");
        printf(" Block C - Classroom List\n");
        printf("=======================================\n");
        printf("%-10s|%-25s\n", "Level", "Room ID");
        printf("---------------------------------------\n");
        printf("%-10s|%-25s\n", "2", "CQCR2001 - 2004");
        printf("%-10s|%-25s\n", "3", "CQCR3001 - 3004");
        printf("=======================================\n");

        printf("Enter Your Classroom (E.g: CQAR2001): ");
        scanf(" %s", class_choice);

        int roomIndex = getRoomIndex(class_choice, fci_block_c_rooms_list, fci_block_c_roomCount);
        if (roomIndex == -1)
        {
            printf("Invalid Classroom Code, Please Type Again.\n");
            continue;
        }

        view_slots(class_choice, fci_block_c_rooms_list, fci_block_c_roomCount);
        return;
    }
};

// ------------------------------- FOM Block Selection Menu -------------------------------
void fom_block_menu()
{
    while (1)
    {
        char fom_block_choice;

        printf("\n");
        printf("=============================\n");
        printf(" Faculty of Management\n");
        printf("=============================\n");
        printf("1. Block A\n");
        printf("2. Block C\n");
        printf("0. Return to Faculty Menu\n");
        printf("=============================\n");
        printf("Enter Your Choice (0-2): ");
        scanf(" %c", &fom_block_choice);
        switch (fom_block_choice)
        {
        case '1':
            printf("You selected Block A under FOM.\n");
            fom_block_a_rooms();
            break;
        case '2':
            printf("You selected Block C under FOM.\n");
            fom_block_c_rooms();
            break;
        case '0':
            return;
        default:
            printf("Invalid option. Please Choose Again (0-2).\n");
        }
    };
}

// ------------------------------- FOM Block A Menu -------------------------------
void fom_block_a_rooms()
{
    char class_choice[20];
    while (1)
    {
        printf("\n");
        printf("=======================================\n");
        printf(" Block A - Classroom List\n");
        printf("=======================================\n");
        printf("%-10s|%-25s\n", "Level", "Room ID");
        printf("---------------------------------------\n");
        printf("%-10s|%-25s\n", "1", "CRAR1001 - 1008");
        printf("%-10s|%-25s\n", "2", "CRAR2001 - 2008");
        printf("%-10s|%-25s\n", "3", "CRAR3001 - 3008");
        printf("=======================================\n");
        printf("Enter Your Classroom (E.g: CRAR1001): ");
        scanf(" %s", class_choice);

        int roomIndex = getRoomIndex(class_choice, fom_block_a_rooms_list, fom_block_a_roomCount);
        if (roomIndex == -1)
        {
            printf("Invalid Classroom Code, Please Type Again.\n");
            continue;
        }

        view_slots(class_choice, fom_block_a_rooms_list, fom_block_a_roomCount);
        return;
    }
}

// ------------------------------- FOM Block C Menu -------------------------------
void fom_block_c_rooms()
{
    char class_choice[20];

    while (1)
    {
        printf("\n");
        printf("=======================================\n");
        printf(" Block C - Classroom List\n");
        printf("=======================================\n");
        printf("%-10s|%-25s\n", "Level", "Room ID");
        printf("---------------------------------------\n");
        printf("%-10s|%-25s\n", "G", "CRCX0001");
        printf("%-10s|%-25s\n", "1", "CRCR1001 - 1003");
        printf("=======================================\n");
        printf("Enter Your Classroom (E.g: CRCX0001): ");
        scanf(" %s", class_choice);

        int roomIndex = getRoomIndex(class_choice, fom_block_c_rooms_list, fom_block_c_roomCount);
        if (roomIndex == -1)
        {
            printf("Invalid Classroom Code, Please Type Again.\n");
            continue;
        }

        view_slots(class_choice, fom_block_c_rooms_list, fom_block_c_roomCount);
        return;
    }
};

// ------------------------------- FAIE Room Menu -------------------------------
void faie_rooms()
{
    char class_choice[20];

    while (1)
    {
        printf("\n");
        printf("========================================================================\n");
        printf(" Faculty of Artificial Intelligence and Engineering - Classroom List\n");
        printf("========================================================================\n");
        printf("%-10s|%-25s\n", "Level", "Room ID");
        printf("------------------------------------------------------------------------\n");
        printf("%-10s|%-25s\n", "1", "CLAR1001, CLAR1002, CLAR1004, CLAR1007, CLAR1009");
        printf("%-10s|%-25s\n", "2", "CLAR2002, CLAR2004 - 2007");
        printf("%-10s|%-25s\n", "3", "CLAR3002, CLAR3005 - 3009");
        printf("%-10s|%-25s\n", "4", "CLAR4020, CLAR4021, CLAR4022, CLAR4025");
        printf("========================================================================\n");
        printf("Enter Your Classroom (E.g: CLAR1001): ");
        scanf(" %s", class_choice);

        int roomIndex = getRoomIndex(class_choice, faie_class_list, faie_roomCount);
        if (roomIndex == -1)
        {
            printf("Invalid Classroom Code, Please Type Again.\n");
            continue;
        }

        view_slots(class_choice, faie_class_list, faie_roomCount);
        return;
    }
}

// ------------------------------- CLC Room Menu -------------------------------
void clc_rooms()
{
    char class_choice[20];

    while (1)
    {
        printf("\n");
        printf("===================================================\n");
        printf(" Central Lecture Complex (CLC) - Classroom List\n");
        printf("===================================================\n");
        printf("%-10s|%-25s\n", "Level", "Room ID");
        printf("===================================================\n");
        printf("%-10s|%-25s\n", "N/A", "CNMX0001, CNMX1001 - 1005");
        printf("===================================================\n");
        printf("Enter Your Classroom (E.g: CNMX0001): ");
        scanf(" %s", class_choice);

        int roomIndex = getRoomIndex(class_choice, clc_class_list, clc_roomCount);
        if (roomIndex == -1)
        {
            printf("Invalid Classroom Code, Please Type Again.\n");
            continue;
        }

        view_slots(class_choice, clc_class_list, clc_roomCount);
        return;
    }
}

// ------------------------------- FCM Block Selection Menu -------------------------------
void fcm_block_menu()
{
    char fcm_block_choice;

    while (1)
    {
        printf("\n");
        printf("====================================\n");
        printf(" Faculty of Creative Multimedia\n");
        printf("====================================\n");
        printf("1. Block A\n");
        printf("2. Block C\n");
        printf("3. Block D\n");
        printf("0. Return to Faculty Menu\n");
        printf("====================================\n");
        printf("Enter Your Choice (0-3): ");
        scanf(" %c", &fcm_block_choice);
        switch (fcm_block_choice)
        {
        case '1':
            printf("You selected Block A under FCM.\n");
            fcm_block_a_menu();
            break;
        case '2':
            printf("You selected Block C under FCM.\n");
            fcm_block_c_menu();
            break;
        case '3':
            printf("You selected Block D under FCM.\n");
            fcm_block_d_menu();
            break;
        case '0':
            return;
        default:
            printf("Invalid option. Please Choose Again (0-3).\n");
        }
    };
}

// ------------------------------- FCM Block A Menu -------------------------------
void fcm_block_a_menu()
{
    char class_choice[20];

    while (1)
    {
        printf("\n");
        printf("=======================================================================================================\n");
        printf(" Block A - Classroom List\n");
        printf("=======================================================================================================\n");
        printf("%-10s|%-25s\n", "Level", "Room ID");
        printf("-------------------------------------------------------------------------------------------------------\n");
        printf("%-10s|%-25s\n", "G", "CJAR0001, CJAR0002");
        printf("%-10s|%-25s\n", "1", "Studio X, Studio 1, Studio 2, CJAR2003 - 2005, Post Production Lab 1, Post Production Lab 2");
        printf("%-10s|%-25s\n", "2", "CJAR3002, CJAR3003, CJAR3007, CJAR3008");
        printf("%-10s|%-25s\n", "3", "CJAR4002 - 4005");
        printf("=======================================================================================================\n");
        printf("Enter Your Classroom (E.g: CJAR0001 / Studio X): ");
        scanf(" %[^\n]", class_choice); // %[^\n] read until new line(\n)

        int roomIndex = getRoomIndex(class_choice, fcm_block_a_rooms_list, fcm_block_a_roomCount);
        if (roomIndex == -1)
        {
            printf("Invalid Classroom Code, Please Type Again.\n");
            continue;
        }

        view_slots(class_choice, fcm_block_a_rooms_list, fcm_block_a_roomCount);
        return;
    }
}

// ------------------------------- FCM Block C Menu -------------------------------
void fcm_block_c_menu()
{
    char class_choice[20];

    while (1)
    {
        printf("\n");
        printf("====================================================\n");
        printf(" Block C - Classroom List\n");
        printf("====================================================\n");
        printf("%-10s|%-25s\n", "Level", "Room ID");
        printf("----------------------------------------------------\n");
        printf("%-10s|%-25s\n", "2", "CJCR2009, CJCR2009A, CJCR2010");
        printf("%-10s|%-25s\n", "3", "CJCR3001 - 3004");
        printf("====================================================\n");
        printf("Enter Your Classroom (E.g: CJCR2009): ");
        scanf(" %s", class_choice);

        int roomIndex = getRoomIndex(class_choice, fcm_block_c_rooms_list, fcm_block_c_roomCount);
        if (roomIndex == -1)
        {
            printf("Invalid Classroom Code, Please Type Again.\n");
            continue;
        }

        view_slots(class_choice, fcm_block_c_rooms_list, fcm_block_c_roomCount);
        return;
    }
};

// ------------------------------- FCM Block D Menu -------------------------------
void fcm_block_d_menu()
{
    char class_choice[20];

    while (1)
    {
        printf("\n");
        printf("========================================================================\n");
        printf(" Block D - Room List\n");
        printf("========================================================================\n");
        printf("%-10s|%-25s\n", "Level", "Room ID");
        printf("------------------------------------------------------------------------\n");
        printf("%-10s|%-25s\n", "2", "Classroom A, Classroom B, Screening Room A, Screening Room B");
        printf("%-10s|%-25s\n", "3", "CJDR4016, CJDR4017, CJDR4018, External Meeting Room");
        printf("========================================================================\n");
        printf("Enter Your Classroom (E.g: CJDR4016 / Classroom A): ");
        scanf(" %[^\n]", class_choice);

        int roomIndex = getRoomIndex(class_choice, fcm_block_d_rooms_list, fcm_block_d_roomCount);
        if (roomIndex == -1)
        {
            printf("Invalid Classroom Code, Please Type Again.\n");
            continue;
        }

        view_slots(class_choice, fcm_block_d_rooms_list, fcm_block_d_roomCount);
        return;
    }
};

//------------------ To Check If The Room Choose Available Or Not ------------------
int getRoomIndex(const char *roomID, char *roomList[], int roomCount)
{
    for (int i = 0; i < roomCount; i++)
    {
        if (strcmp(roomList[i], roomID) == 0)
        {
            return i; // found & get its array Index
        }
    }
    return -1; // not found
};

//------------------------------- Function To Book Time Slot -------------------------------
void view_slots(const char *roomID, char *roomList[], int roomCount)
{
    int slot;
    int roomIndex = getRoomIndex(roomID, roomList, roomCount);

    do
    {
        printf("\n Available Slots for %s\n", roomID);
        printf("===================================\n");
        printf("| Slot | Time            | Status |\n");
        printf("===================================\n");

        for (int i = 0; i < MAX_SLOTS; i++)
        {
            const char *status = is_already_booked(roomList[roomIndex], timeSlots[i]) ? "Booked" : "Free";
            printf("| %-4d | %-14s | %-6s |\n", i, timeSlots[i], status);
        }

        printf("===================================\n");
        printf("Enter Your Time Slot (0-9): ");
        scanf(" %d", &slot);

        if (slot < 0 || slot >= MAX_SLOTS)
        {
            printf("Invalid Time Slot. Please Choose Again. (0-9): \n");
        }

        else if (is_already_booked(roomID, timeSlots[slot]))
        {
            printf("Sorry, This Time Slot Is Already Full. Please Choose Again.\n");
        }

        else
        {
            // Save reservation in memory instead of file
            if (reservationCount < MAX_RESERVATIONS)
            {
                snprintf(reservations[reservationCount], sizeof(reservations[reservationCount]),
                         "%s - %s", roomID, timeSlots[slot]);
                reservationCount++;
                printf("Successfully booked for classroom %s at time slot %d.\n", roomID, slot);
                break;
            }
            else
            {
                printf("Error: Reservation storage is full! Unable to Make The Booking\n");
                exit(0);
            }
        }
    } while (1);
}

// ---------------- Check If Time Slot Is Already Booked ----------------
int is_already_booked(const char *roomID, const char *timeSlot)
{
    char target[200];
    snprintf(target, sizeof(target), "%s - %s", roomID, timeSlot);

    for (int i = 0; i < reservationCount; i++)
    {
        if (strcmp(reservations[i], target) == 0)
        {
            return 1; // already booked
        }
    }
    return 0; // available
}

// ------------------------------- Function To Give Feedback -------------------------------
void give_feedback()
{
    char feedback[MAX_FEEDBACKS_LENGTH];
    printf("\nEnter your feedback: ");
    scanf(" %[^\n]%*c", feedback);

    if (feedbackCount < MAX_FEEDBACKS)
    {
        strcpy(feedbacks[feedbackCount], feedback);
        feedbackCount++;
        printf("Thank you for your feedback! Have A Nice Day\n");
    }
    else
    {
        printf("Error: Feedback Storage Is Full!\n");
        return;
    }
};

// ------------------------------- Function To View Feedback -------------------------------
void view_feedback()
{
    if (feedbackCount == 0)
    {
        printf("\nNo feedback found.\n");
        return;
    }

    printf("===============================================\n");
    printf("                 User Feedback                 ");
    printf("\n==============================================\n");
    for (int i = 0; i < feedbackCount; i++)
    {
        printf("%d. %s\n", i + 1, feedbacks[i]);
    }
    printf("===============================================\n");
}

// ------------------------------- Function To Cancel Reservation Feedback -------------------------------
void cancel_reservation()
{
    char roomID[50];
    int slot;
    printf("\nEnter the Room ID to cancel: ");
    scanf(" %[^\n]", roomID);

    printf("Enter the slot number (0 - %d): ", MAX_SLOTS - 1);
    scanf(" %d", &slot);

    if (slot < 0 || slot >= MAX_SLOTS)
    {
        printf("Invalid slot number! Please Type Again!\n");
        return;
    }

    char target[200];
    snprintf(target, sizeof(target), "%s - %s", roomID, timeSlots[slot]);

    int found = 0;
    for (int i = 0; i < reservationCount; i++)
    {
        if (strcmp(reservations[i], target) == 0)
        {
            found = 1;
            // Shift all later reservations up
            for (int j = i; j < reservationCount - 1; j++)
            {
                strcpy(reservations[j], reservations[j + 1]);
            }
            reservationCount--;
            break;
        }
    }

    if (!found)
    {
        printf("Reservation Not Found!\n");
    }
    else
    {
        printf("Reservation Successfully Cancelled.\n");
    }
}

// ------------------------------- Functions to View Reservation -------------------------------
void view_reservations()
{
    if (reservationCount == 0)
    {
        printf("\nNo reservations found.\n");
        return;
    }

    printf("======================================================\n");
    printf("                  Current Reservations                 ");
    printf("\n======================================================\n");
    for (int i = 0; i < reservationCount; i++)
    {
        printf("%d. %s\n", i + 1, reservations[i]);
    }
    printf("======================================================\n");
}
