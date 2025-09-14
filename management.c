#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Account {
    int Accountnumber;
    char name[50];
    float balance;
};

void createAccount(struct Account *acc) {
    printf("\nenter Account number : ");
    scanf("%d", acc ->Accountnumber);
    getchar(); // consume newline
    printf("enter account holder name : ");
    fgets(acc ->name, sizeof(acc ->name), stdin);
    acc ->name[strcspn(acc ->name, "\n")] = 0; // remove newline
    printf("enter initial balance : ");
    scanf("%f", &acc ->balance);
    printf("Account created succesfully!\n");
}

void deposit(struct Account *acc) {
    float amount;
    printf("\nenter amount to deposit  : ");
    scanf("%f", &amount);
    if (amount > acc ->balance) {
        printf("Insufficient Balance!\n");
    } else {
        acc->balance -= amount;
        printf("Withdrawal sucessful! new balance = %.2f\n", acc->balance);
    }
}

void checkbalance(struct Account *acc) {
    printf("\nAccount number : %d\n", acc->Accountnumber);
    printf("Account holder : %s\n", acc->name);
    printf("Balance : %.2f\n", acc->balance);
}

int main() {
    struct Account acc;
    int choice;
    int created = 0;

    while (1) {
        printf("\n==============================\n");
        printf("       BANK MANAGEMENT SYSTEM\n");
        printf("==============================\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. Exit\n");
        printf("enter your choice : ");
        scanf("%d", &choice);
       
        switch (choice) {
            case 1 :
            createAccount(&acc);
            created = 1;
            break;
            case 2 :
            if (created)
                deposit(&acc);
                else 
                printf("please create an account first!\n");
            break;
            case 3 :
            if (created)
                withdraw(&acc);
            else
                printf("please create an account first!\n");
            break;
            case 4 : 
            if (created)
                checkbalance(&acc);
            else
                printf("Thank you for using the bank management system!\n");
                exit(0);
            default:
            printf("invalid choice! try again. \n");

        }
        
    
    }

}