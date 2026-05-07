#include <stdio.h>
#include <string.h>

#define MAX 50

struct Bus
{
    int busNo;
    char driver[30], arrival[10], departure[10], from[30], to[30];
    int seats[32];
} buses[MAX];

int count = 0;

// ================= FILE HANDLING =================

void saveToFile()
{
    FILE *fp = fopen("buses.dat", "wb");
    if (fp == NULL)
    {
        printf("Error saving file!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(buses, sizeof(struct Bus), count, fp);
    fclose(fp);
}

void loadFromFile()
{
    FILE *fp = fopen("buses.dat", "rb");
    if (fp == NULL)
        return;

    fread(&count, sizeof(int), 1, fp);

    if (count < 0 || count > MAX)
    {
        printf("File corrupted!\n");
        count = 0;
        fclose(fp);
        return;
    }

    fread(buses, sizeof(struct Bus), count, fp);
    fclose(fp);
}

// ================= UTIL =================

void clearBuffer()
{
    while (getchar() != '\n')
        ;
}

void header()
{
    printf("\n=====================================\n");
    printf("     BUS RESERVATION SYSTEM\n");
    printf("=====================================\n");
}

// ================= FUNCTIONS =================

void addBus()
{
    header();

    if (count >= MAX)
    {
        printf("Bus limit reached!\n");
        return;
    }

    printf("Enter Bus Details\n");
    printf("---------------------------\n");

    printf("Bus No       : ");
    scanf("%d", &buses[count].busNo);
    clearBuffer();

    printf("Driver Name  : ");
    fgets(buses[count].driver, 30, stdin);
    buses[count].driver[strcspn(buses[count].driver, "\n")] = 0;

    printf("From         : ");
    fgets(buses[count].from, 30, stdin);
    buses[count].from[strcspn(buses[count].from, "\n")] = 0;

    printf("To           : ");
    fgets(buses[count].to, 30, stdin);
    buses[count].to[strcspn(buses[count].to, "\n")] = 0;

    printf("Arrival Time : ");
    fgets(buses[count].arrival, 10, stdin);
    buses[count].arrival[strcspn(buses[count].arrival, "\n")] = 0;

    printf("Departure    : ");
    fgets(buses[count].departure, 10, stdin);
    buses[count].departure[strcspn(buses[count].departure, "\n")] = 0;

    for (int i = 0; i < 32; i++)
        buses[count].seats[i] = 0;

    count++;
    saveToFile();

    printf("\n✔️ Bus Added Successfully!\n");
}

void viewBuses()
{
    header();

    if (count == 0)
    {
        printf("No buses available!\n");
        return;
    }

    printf("------------------------------------------------------------\n");
    printf("No   Driver        Route        Arrival   Departure\n");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        printf("%-4d %-12s %-10s->%-8s %-8s %-8s\n",
               buses[i].busNo,
               buses[i].driver,
               buses[i].from,
               buses[i].to,
               buses[i].arrival,
               buses[i].departure);
    }
}

void searchBus()
{
    header();

    int num, found = 0;

    printf("Enter Bus Number: ");
    scanf("%d", &num);

    for (int i = 0; i < count; i++)
    {
        if (buses[i].busNo == num)
        {
            printf("\n✔️ Bus Found!\n");
            printf("Driver : %s\n", buses[i].driver);
            printf("Route  : %s -> %s\n", buses[i].from, buses[i].to);
            printf("Arrival: %s | Departure: %s\n",
                   buses[i].arrival, buses[i].departure);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("❌ Bus not found!\n");
}

void showSeats(int i)
{
    printf("\nSeat Layout (B=Booked, F=Free)\n");
    printf("--------------------------------\n");

    for (int j = 0; j < 32; j++)
    {
        printf("%2d(%c) ", j + 1, buses[i].seats[j] ? 'B' : 'F');
        if ((j + 1) % 8 == 0)
            printf("\n");
    }
}

void bookSeat()
{
    header();

    int num, seat;

    printf("Enter Bus Number: ");
    scanf("%d", &num);

    for (int i = 0; i < count; i++)
    {
        if (buses[i].busNo == num)
        {

            showSeats(i);

            printf("\nEnter Seat Number (1-32): ");
            scanf("%d", &seat);

            if (seat < 1 || seat > 32)
            {
                printf("Invalid seat number!\n");
                return;
            }

            if (buses[i].seats[seat - 1] == 0)
            {
                buses[i].seats[seat - 1] = 1;
                saveToFile();
                printf("✔️ Seat Booked Successfully!\n");
            }
            else
            {
                printf("❌ Seat already booked!\n");
            }

            showSeats(i);
            return;
        }
    }

    printf("Bus not found!\n");
}

// ================= MAIN =================

int main()
{
    int ch;

    loadFromFile();

    while (1)
    {
        header();

        printf("1. Add Bus\n");
        printf("2. View Buses\n");
        printf("3. Search Bus\n");
        printf("4. Book Seat\n");
        printf("5. Exit\n");
        printf("-------------------------------------\n");
        printf("Enter Choice: ");

        if (scanf("%d", &ch) != 1)
        {
            printf("Invalid input!\n");
            clearBuffer();
            continue;
        }

        switch (ch)
        {
        case 1:
            addBus();
            break;
        case 2:
            viewBuses();
            break;
        case 3:
            searchBus();
            break;
        case 4:
            bookSeat();
            break;
        case 5:
            saveToFile();
            printf("Thank you!\n");
            return 0;
        default:
            printf("Invalid choice!\n");
        }
    }
}
