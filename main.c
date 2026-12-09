#include "atm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char line[64], *end;
    long choice;

    printf("=====================================\n");
    printf("       ATM MANAGEMENT SYSTEM\n");
    printf("=====================================\n");

    while (1) {
        printf("\n----------- MAIN MENU -----------\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        if (fgets(line, sizeof(line), stdin) == NULL)
            break;

        choice = strtol(line, &end, 10);
        if (end == line || (*end != '\n' && *end != '\0')) {
            printf("Invalid input. Please enter 1, 2 or 3.\n");
            continue;
        }

        switch ((int)choice) {
            case 1:
                create_account();
                break;
            case 2:
                login();
                break;
            case 3:
                printf("Thank you for using the ATM Management System.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
