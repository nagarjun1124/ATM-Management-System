#ifndef ATM_H
#define ATM_H

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 10
#define NAME_LENGTH 50
#define PIN_LENGTH 5

typedef struct {
    char type[12];
    double amount;
    double balance_after;
} Transaction;

typedef struct {
    int account_number;
    char name[NAME_LENGTH];
    char pin[PIN_LENGTH];
    double balance;
    int failed_attempts;
    int locked;
    Transaction transactions[MAX_TRANSACTIONS];
    int transaction_count;
} Account;

void create_account(void);
void login(void);

#endif
