#include "atm.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static Account accounts[MAX_ACCOUNTS];
static int account_count = 0;
static int next_account_number = 1001;

static void read_line(const char *prompt, char *buffer, size_t size)
{
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
}

static int read_int(const char *prompt)
{
    char line[64], *end;
    long value;
    while (1) {
        read_line(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);
        if (end != line && *end == '\0')
            return (int)value;
        printf("Invalid input. Please enter a whole number.\n");
    }
}

static double read_amount(const char *prompt)
{
    char line[64], *end;
    double value;
    while (1) {
        read_line(prompt, line, sizeof(line));
        value = strtod(line, &end);
        if (end != line && *end == '\0' && value > 0.0)
            return value;
        printf("Enter a valid amount greater than zero.\n");
    }
}

static void add_transaction(Account *account, const char *type, double amount)
{
    int index;
    if (account->transaction_count < MAX_TRANSACTIONS) {
        index = account->transaction_count++;
    } else {
        for (int i = 1; i < MAX_TRANSACTIONS; i++)
            account->transactions[i - 1] = account->transactions[i];
        index = MAX_TRANSACTIONS - 1;
    }

    snprintf(account->transactions[index].type,
             sizeof(account->transactions[index].type), "%s", type);
    account->transactions[index].amount = amount;
    account->transactions[index].balance_after = account->balance;
}

static Account *find_account(int account_number)
{
    for (int i = 0; i < account_count; i++) {
        if (accounts[i].account_number == account_number)
            return &accounts[i];
    }
    return NULL;
}

void create_account(void)
{
    Account *account;
    char name[NAME_LENGTH], pin[32], confirm_pin[32];

    if (account_count >= MAX_ACCOUNTS) {
        printf("\nSorry, the system has reached its account limit.\n");
        return;
    }

    read_line("\nEnter account holder name: ", name, sizeof(name));
    if (name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }

    read_line("Set a 4-digit PIN: ", pin, sizeof(pin));
    if (strlen(pin) != 4 || strspn(pin, "0123456789") != 4) {
        printf("PIN must contain exactly 4 digits. Account not created.\n");
        return;
    }

    read_line("Confirm your PIN: ", confirm_pin, sizeof(confirm_pin));
    if (strcmp(pin, confirm_pin) != 0) {
        printf("PINs do not match. Account not created.\n");
        return;
    }

    account = &accounts[account_count++];
    memset(account, 0, sizeof(*account));
    account->account_number = next_account_number++;
    snprintf(account->name, sizeof(account->name), "%s", name);
    memcpy(account->pin, pin, PIN_LENGTH);
    account->balance = 0.0;

    printf("\nAccount created successfully!\n");
    printf("Account holder : %s\n", account->name);
    printf("Account number : %d\n", account->account_number);
    printf("Initial balance: Rs. %.2f\n", account->balance);
}

static void deposit(Account *account)
{
    double amount = read_amount("\nEnter amount to deposit: Rs. ");
    account->balance += amount;
    add_transaction(account, "Deposit", amount);
    printf("Deposit successful. Updated balance: Rs. %.2f\n", account->balance);
}

static void withdraw(Account *account)
{
    double amount = read_amount("\nEnter amount to withdraw: Rs. ");
    if (amount > account->balance) {
        printf("Insufficient balance. Transaction cancelled.\n");
        return;
    }
    account->balance -= amount;
    add_transaction(account, "Withdraw", amount);
    printf("Please collect your cash.\n");
    printf("Updated balance: Rs. %.2f\n", account->balance);
}

static void show_balance(const Account *account)
{
    printf("\nAvailable balance: Rs. %.2f\n", account->balance);
}

static void change_pin(Account *account)
{
    char current[32], new_pin[32], confirm[32];

    read_line("\nEnter current PIN: ", current, sizeof(current));
    if (strcmp(current, account->pin) != 0) {
        printf("Incorrect current PIN. PIN not changed.\n");
        return;
    }

    read_line("Enter new 4-digit PIN: ", new_pin, sizeof(new_pin));
    if (strlen(new_pin) != 4 || strspn(new_pin, "0123456789") != 4) {
        printf("PIN must contain exactly 4 digits.\n");
        return;
    }

    read_line("Confirm new PIN: ", confirm, sizeof(confirm));
    if (strcmp(new_pin, confirm) != 0) {
        printf("PINs do not match. PIN not changed.\n");
        return;
    }

    memcpy(account->pin, new_pin, PIN_LENGTH);
    printf("PIN changed successfully.\n");
}

static void mini_statement(const Account *account)
{
    printf("\n----------- MINI STATEMENT -----------\n");
    printf("Account number: %d\n", account->account_number);
    printf("Account holder: %s\n", account->name);

    if (account->transaction_count == 0) {
        printf("No transactions available.\n");
    } else {
        printf("%-12s %-14s %-18s\n", "Type", "Amount (Rs.)", "Balance (Rs.)");
        for (int i = 0; i < account->transaction_count; i++) {
            const Transaction *t = &account->transactions[i];
            printf("%-12s %-14.2f %-18.2f\n",
                   t->type, t->amount, t->balance_after);
        }
    }
    printf("--------------------------------------\n");
}

static void account_menu(Account *account)
{
    int choice;
    do {
        printf("\n========== ATM MENU ==========\n");
        printf("Welcome, %s\n", account->name);
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Balance Inquiry\n");
        printf("4. Change PIN\n");
        printf("5. Mini Statement\n");
        printf("6. Logout\n");

        choice = read_int("Enter your choice: ");
        switch (choice) {
            case 1: deposit(account); break;
            case 2: withdraw(account); break;
            case 3: show_balance(account); break;
            case 4: change_pin(account); break;
            case 5: mini_statement(account); break;
            case 6: printf("Logged out successfully.\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
}

void login(void)
{
    int number;
    char pin[32];
    Account *account;

    number = read_int("\nEnter account number: ");
    account = find_account(number);

    if (account == NULL) {
        printf("Account not found.\n");
        return;
    }

    if (account->locked) {
        printf("This account is locked due to repeated failed login attempts.\n");
        return;
    }

    while (account->failed_attempts < 3) {
        read_line("Enter your 4-digit PIN: ", pin, sizeof(pin));
        if (strcmp(pin, account->pin) == 0) {
            account->failed_attempts = 0;
            printf("\nLogin successful.\n");
            account_menu(account);
            return;
        }

        account->failed_attempts++;
        printf("Incorrect PIN. Attempts remaining: %d\n",
               3 - account->failed_attempts);
    }

    account->locked = 1;
    printf("Account locked after 3 consecutive failed login attempts.\n");
}
