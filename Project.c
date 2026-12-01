
#include <stdio.h>
#include <string.h>

#define MAX 2

int customerID[MAX];
char customerName[MAX][50];
int previousUnits[MAX];
int currentUnits[MAX];
int bill[MAX];

int count = 0;

int readInt(char message[]);
void addCustomer();
void displayCustomers();
void updateCustomer();
int findCustomer(int *ids, int total, int target);
void searchCustomer();
int calculateBill(int units);
void calculateAllBills();
void compareConsumption();
void highestConsumer();
void monthlySummary();
void clearInputBuffer();

int main()
{
    int choice;

    do
    {
        printf("\nELECTRICITY BILL MANAGEMENT SYSTEM\n");
        printf("1. Add Customer\n");
        printf("2. Display All Customers\n");
        printf("3. Update Customer Units\n");
        printf("4. Search Customer\n");
        printf("5. Calculate All Bills\n");
        printf("6. Compare Consumption\n");
        printf("7. Find Highest Consumer\n");
        printf("8. Monthly Summary\n");
        printf("0. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
            case 1:
                addCustomer();
                break;

            case 2:
                displayCustomers();
                break;

            case 3:
                updateCustomer();
                break;

            case 4:
                searchCustomer();
                break;

            case 5:
                calculateAllBills();
                break;

            case 6:
                compareConsumption();
                break;

            case 7:
                highestConsumer();
                break;

            case 8:
                monthlySummary();
                break;

            case 0:
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid input. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}


int readInt(char message[])
{
    int value;

    printf("%s", message);

    while (scanf("%d", &value) != 1)
    {
        printf("Invalid input. Enter a number: ");
        clearInputBuffer();
    }

    clearInputBuffer();
    return value;
}

void clearInputBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

void addCustomer()
{
    int id;
    int oldUnits, newUnits;

    if (count == MAX)
    {
        printf("Customer limit reached!\n");
        return;
    }

    id = readInt("Enter Customer ID: ");
    if (findCustomer(customerID, count, id) != -1)
    {
        printf("This Customer ID already exists!\n");
        return;
    }

    printf("Enter Customer Name: ");
    fgets(customerName[count], 50, stdin);
    customerName[count][strcspn(customerName[count], "\n")] = '\0';
    oldUnits = readInt("Enter Previous Month Units: ");
    newUnits = readInt("Enter Current Month Units: ");

    if (oldUnits < 0 || newUnits < 0)
    {
        printf("Units cannot be negative. Customer was not added.\n");
        return;
    }

    customerID[count] = id;
    previousUnits[count] = oldUnits;
    currentUnits[count] = newUnits;

    bill[count] = calculateBill(currentUnits[count]);

    count++;

    printf("Customer added successfully!\n");
}

int calculateBill(int units)
{
    int amount = 0;

    if (units <= 100)
    {
        amount = units * 5;
    }
    else if (units <= 200)
    {
        amount = (100 * 5) + (units - 100) * 7;
    }
    else
    {
        amount = (100 * 5) + (100 * 7)
                 + (units - 200) * 10;
    }

    return amount;
}

void calculateAllBills()
{
    int i;

    if (count == 0)
    {
        printf("No customer records found!\n");
        return;
    }
    for (i = 0; i < count; i++)
    {
        bill[i] = calculateBill(currentUnits[i]);
    }
    printf("All electricity bills calculated successfully!\n");
}

void displayCustomers()
{
    int i;

    if (count == 0)
    {
        printf("No customer records found!\n");
        return;
    }

    printf("\nID\tName\t\tPrevious\tCurrent\tBill\n");
    for (i = 0; i < count; i++)
    {
        printf("%d\t%-15s\t%d\t\t%d\t%d Tk\n",
               customerID[i],
               customerName[i],
               previousUnits[i],
               currentUnits[i],
               bill[i]);
    }
}

void updateCustomer()
{
    int id, index;
    int newUnits;

    id = readInt("Enter Customer ID to update: ");
    index = findCustomer(customerID, count, id);
    if (index == -1)
    {
        printf("Customer not found!\n");
        return;
    }

    newUnits = readInt("Enter new current month units: ");
    if (newUnits < 0)
    {
        printf("Units cannot be negative. Update cancelled.\n");
        return;
    }
    previousUnits[index] = currentUnits[index];
    currentUnits[index] = newUnits;
    bill[index] = calculateBill(currentUnits[index]);
    printf("Customer information updated successfully!\n");
}

int findCustomer(int *ids, int total, int target)
{
    int i;
    int *ptr = ids;

    for (i = 0; i < total; i++)
    {
        if (*(ptr + i) == target)
        {
            return i;
        }
    }
    return -1;
}

void searchCustomer()
{
    int id, index;

    id = readInt("Enter Customer ID to search: ");

    index = findCustomer(customerID, count, id);

    if (index == -1)
    {
        printf("Customer not found!\n");
    }
    else
    {
        printf("\nCustomer Found!\n");
        printf("Customer ID: %d\n", customerID[index]);
        printf("Name: %s\n", customerName[index]);
        printf("Previous Units: %d\n", previousUnits[index]);
        printf("Current Units: %d\n", currentUnits[index]);
        printf("Electricity Bill: %d Tk\n", bill[index]);
    }
}

void compareConsumption()
{
    int i;
    if (count == 0)
    {
        printf("No customer records found!\n");
        return;
    }

    printf("\nCONSUMPTION COMPARISON\n");

    for (i = 0; i < count; i++)
    {
        printf("%s: ", customerName[i]);

        if (currentUnits[i] > previousUnits[i])
        {
            printf("Consumption increased by %d units.\n",
                   currentUnits[i] - previousUnits[i]);
        }
        else if (currentUnits[i] < previousUnits[i])
        {
            printf("Consumption decreased by %d units.\n",
                   previousUnits[i] - currentUnits[i]);
        }
        else
        {
            printf("Consumption remained the same.\n");
        }
    }
}

void highestConsumer()
{
    int i;
    int highest = 0;

    if (count == 0)
    {
        printf("No customer records found!\n");
        return;
    }

    for (i = 1; i < count; i++)
    {
        if (currentUnits[i] > currentUnits[highest])
        {
            highest = i;
        }
    }

    printf("\nHighest Consumer:\n");
    printf("Name: %s\n", customerName[highest]);
    printf("Customer ID: %d\n", customerID[highest]);
    printf("Units Used: %d\n", currentUnits[highest]);
}

void monthlySummary()
{
    int i;
    int totalUnits = 0;
    int totalRevenue = 0;
    float average;

    if (count == 0)
    {
        printf("No customer records found!\n");
        return;
    }

    calculateAllBills();

    for (i = 0; i < count; i++)
    {
        totalUnits += currentUnits[i];
        totalRevenue += bill[i];
    }

    average = (float) totalUnits / count;

    printf("\nMONTHLY SUMMARY\n");
    printf("Total Customers: %d\n", count);
    printf("Total Units Used: %d\n", totalUnits);
    printf("Average Consumption: %.2f units\n", average);
    printf("Total Electricity Revenue: %d Tk\n", totalRevenue);
}
