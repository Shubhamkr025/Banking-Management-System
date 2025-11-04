// Bank Management System (VS Code / CMD Friendly)

#include <stdio.h>   // printf(), scanf()
#include <stdlib.h>  // exit(), system()
#include <time.h>    // time(), ctime()
#include <string.h>  // strcpy(), strcat()

char name[50];
int dip_amt, amt = 10000, acc_no, ac, count = 0; // Global variables
int trans_amt;
int with_amt;

// Function Declarations
void deposit_money();
void withdraw_money();
void transfer_money();
void checkDetail();
void LastDetail();
void transaction_details();
void menu();
void divider();

// Utility function
void divider()
{
    for (int i = 0; i < 50; i++)
        printf("-");
    printf("\n");
}

// Driver function
int main()
{
    FILE *ptr = fopen("Account.txt", "w");
    if (ptr == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    printf("Enter your name: ");
    scanf(" %[^\n]", name);
    fprintf(ptr, "Name : %s\n", name);

    printf("Enter your account no.: ");
    scanf("%d", &acc_no);
    fprintf(ptr, "Account no. : %d\n", acc_no);

    fclose(ptr);

    int ch;
    while (1)
    {
        menu();
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            deposit_money();
            break;
        case 2:
            withdraw_money();
            break;
        case 3:
            transfer_money();
            break;
        case 4:
            checkDetail();
            break;
        case 5:
            transaction_details();
            break;
        case 6:
            LastDetail();
            printf("\nExiting program...\n");
            return 0;
        default:
            printf("***** Invalid choice *****\n");
            break;
        }

        printf("\nPress Enter to continue...");
        getchar(); // To consume leftover newline
        getchar(); // Wait for Enter key
    }

    return 0;
}

// ---------------------------------------------------------

void menu()
{
    divider();
    printf("\t\tMENU\n");
    divider();
    printf("1. Deposit Money\n");
    printf("2. Withdraw Money\n");
    printf("3. Transfer Money\n");
    printf("4. Account Details\n");
    printf("5. Transaction Details\n");
    printf("6. Exit\n");
    divider();
}

// ---------------------------------------------------------

void deposit_money()
{
    time_t tm;
    time(&tm);
    FILE *ptr = fopen("Account.txt", "a");

    printf("\n***** DEPOSIT MONEY *****\n");
    divider();

    printf("Enter amount to deposit: ");
    scanf("%d", &dip_amt);

    if (dip_amt <= 0)
    {
        printf("Invalid amount!\n");
        fclose(ptr);
        return;
    }

    amt += dip_amt;
    printf("Money Deposited Successfully!\n");
    printf("Current Balance: %d\n", amt);

    fprintf(ptr, "\nRs%d deposited.\n", dip_amt);
    fprintf(ptr, "Date/Time: %s\n", ctime(&tm));

    count++;
    fclose(ptr);
}

// ---------------------------------------------------------

void withdraw_money()
{
    time_t tm;
    time(&tm);
    FILE *ptr = fopen("Account.txt", "a");

    printf("\n***** WITHDRAW MONEY *****\n");
    divider();

    printf("Enter amount to withdraw: ");
    scanf("%d", &with_amt);

    if (with_amt <= 0)
    {
        printf("Invalid amount!\n");
    }
    else if (amt < with_amt)
    {
        printf("Insufficient balance!\n");
    }
    else
    {
        amt -= with_amt;
        printf("Money Withdrawn Successfully!\n");
        printf("Current Balance: %d\n", amt);

        fprintf(ptr, "\nRs%d withdrawn.\n", with_amt);
        fprintf(ptr, "Date/Time: %s\n", ctime(&tm));

        count++;
    }

    fclose(ptr);
}

// ---------------------------------------------------------

void transfer_money()
{
    time_t tm;
    time(&tm);
    FILE *ptr = fopen("Account.txt", "a");

    printf("\n***** TRANSFER MONEY *****\n");
    divider();

    printf("Enter recipient account no.: ");
    scanf("%d", &ac);
    printf("Enter amount to transfer: ");
    scanf("%d", &trans_amt);

    if (trans_amt <= 0)
    {
        printf("Invalid amount!\n");
    }
    else if (amt < trans_amt)
    {
        printf("Insufficient balance!\n");
    }
    else
    {
        amt -= trans_amt;
        printf("Money Transferred Successfully!\n");
        printf("Current Balance: %d\n", amt);

        fprintf(ptr, "\nRs%d transferred to account %d.\n", trans_amt, ac);
        fprintf(ptr, "Date/Time: %s\n", ctime(&tm));

        count++;
    }

    fclose(ptr);
}

// ---------------------------------------------------------

void checkDetail()
{
    printf("\n***** ACCOUNT DETAILS *****\n");
    divider();
    printf("Name : %s\n", name);
    printf("Account No. : %d\n", acc_no);
    printf("Total Balance : %d\n", amt);
    printf("Total Transactions : %d\n", count);
    divider();
}

// ---------------------------------------------------------

void transaction_details()
{
    FILE *ptr = fopen("Account.txt", "r");
    if (ptr == NULL)
    {
        printf("\nNo transaction record found.\n");
        return;
    }

    printf("\n***** TRANSACTION DETAILS *****\n");
    divider();

    char ch;
    while ((ch = fgetc(ptr)) != EOF)
    {
        putchar(ch);
    }

    fclose(ptr);
}

// ---------------------------------------------------------

void LastDetail()
{
    printf("\n***** FINAL ACCOUNT SUMMARY *****\n");
    divider();
    printf("Name : %s\n", name);
    printf("Account No. : %d\n", acc_no);
    printf("Final Balance : %d\n", amt);
    printf("Total Transactions : %d\n", count);
    divider();
}
