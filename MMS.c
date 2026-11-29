#include <stdio.h>
#include <string.h>

/* Shared global arrays */
char movies[4][30] = {
    "Avengers",
    "Jawan",
    "Avatar",
    "Frozen"
};

int prices[4] = {500, 400, 600, 350};

char showtimes[3][20] = {
    "12:00 PM",
    "3:00 PM",
    "6:00 PM"
};

/* Helper function to clear leftover characters in stdin */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard invalid input */
    }
}

/* Function declarations */
int selectMovie(void);
int selectShowtime(void);
int selectSeatType(void);
int getTicketQuantity(void);
float calculateBill(int movie, int quantity, int seatType);
void getCustomerName(char name[]);
void printReceipt(char name[], int movie, int time,
                  int quantity, int seatType, float total);

int main(void)
{
    int choice, movie, time, seatType, quantity;
    float total;
    char name[50];

    while (1)
    {
        printf("\n================================\n");
        printf("      MOVIE TICKET BOOKING\n");
        printf("================================\n");
        printf("1. Book Movie Ticket\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input. Please enter a number (1 or 2).\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        switch (choice)
        {
            case 1:
                movie = selectMovie();
                time = selectShowtime();
                seatType = selectSeatType();
                quantity = getTicketQuantity();
                getCustomerName(name);

                total = calculateBill(movie, quantity, seatType);

                printReceipt(name, movie, time, quantity,
                             seatType, total);
                break;

            case 2:
                printf("\nThank you for using our system!\n");
                return 0;

            default:
                printf("\nInvalid menu choice. Please choose 1 or 2.\n");
        }
    }
}

/* Warda Zakir's module: Movie display and selection */
int selectMovie(void)
{
    int choice;

    printf("\n===== AVAILABLE MOVIES =====\n");
    for (int i = 0; i < 4; i++)
    {
        printf("%d. %s - Rs.%d\n", i + 1, movies[i], prices[i]);
    }

    do
    {
        printf("Select a movie (1-4): ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Please enter a valid number.\n");
            clearInputBuffer();
            choice = 0;
            continue;
        }

        clearInputBuffer();

        if (choice < 1 || choice > 4)
        {
            printf("Invalid selection. Try again.\n");
        }
    } while (choice < 1 || choice > 4);

    return choice - 1;
}

/* Haseeb's module: Showtime and seat category selection */
int selectShowtime(void)
{
    int choice;

    printf("\n===== AVAILABLE SHOWTIMES =====\n");
    for (int i = 0; i < 3; i++)
    {
        printf("%d. %s\n", i + 1, showtimes[i]);
    }

    do
    {
        printf("Select showtime (1-3): ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Please enter a valid number.\n");
            clearInputBuffer();
            choice = 0;
            continue;
        }

        clearInputBuffer();

        if (choice < 1 || choice > 3)
        {
            printf("Invalid showtime. Try again.\n");
        }
    } while (choice < 1 || choice > 3);

    return choice - 1;
}

int selectSeatType(void)
{
    int choice;

    printf("\n===== SEAT CATEGORY =====\n");
    printf("1. Standard Seat\n");
    printf("2. Premium Seat (+ Rs.200 per ticket)\n");

    do
    {
        printf("Select seat category (1-2): ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Please enter a valid number.\n");
            clearInputBuffer();
            choice = 0;
            continue;
        }

        clearInputBuffer();

        if (choice < 1 || choice > 2)
        {
            printf("Invalid category. Try again.\n");
        }
    } while (choice < 1 || choice > 2);

    return choice;
}

/* Hamza's module: Ticket quantity and bill calculation */
int getTicketQuantity(void)
{
    int quantity;

    do
    {
        printf("\nEnter number of tickets (1-10): ");
        if (scanf("%d", &quantity) != 1)
        {
            printf("Please enter a valid number from 1 to 10.\n");
            clearInputBuffer();
            quantity = 0;
            continue;
        }

        clearInputBuffer();

        if (quantity < 1 || quantity > 10)
        {
            printf("Please enter a quantity from 1 to 10.\n");
        }
    } while (quantity < 1 || quantity > 10);

    return quantity;
}

float calculateBill(int movie, int quantity, int seatType)
{
    float total;
    char student;

    total = (float)(prices[movie] * quantity);

    if (seatType == 2)
    {
        total = total + (200.0f * quantity);
    }

    do
    {
        printf("Are you a student? (y/n): ");
        if (scanf(" %c", &student) != 1)
        {
            clearInputBuffer();
            student = '\0';
            continue;
        }
        clearInputBuffer();

        if (student != 'y' && student != 'Y' && student != 'n' && student != 'N')
        {
            printf("Please enter 'y' or 'n'.\n");
        }
    } while (student != 'y' && student != 'Y' && student != 'n' && student != 'N');

    if (student == 'y' || student == 'Y')
    {
        total = total - (total * 0.10f);
        printf("10%% student discount applied.\n");
    }

    return total;
}

/* Alishba's module: Customer details and booking receipt */
void getCustomerName(char name[])
{
    printf("\nEnter customer name: ");
    scanf(" %49[^\n]", name);
    clearInputBuffer();
}

void printReceipt(char name[], int movie, int time,
                  int quantity, int seatType, float total)
{
    printf("\n================================\n");
    printf("          BOOKING RECEIPT\n");
    printf("================================\n");
    printf("Customer: %s\n", name);
    printf("Movie: %s\n", movies[movie]);
    printf("Showtime: %s\n", showtimes[time]);
    printf("Tickets: %d\n", quantity);

    if (seatType == 1)
        printf("Seat category: Standard\n");
    else
        printf("Seat category: Premium\n");

    printf("--------------------------------\n");
    printf("Total amount: Rs.%.2f\n", total);
    printf("================================\n");
    printf("       BOOKING SUCCESSFUL!\n");
    printf("Thank you for choosing us!\n");
}
