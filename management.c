#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_ACCOUNTS 100
#define MIN_BALANCE 500.0
#define FILENAME "accounts.dat"

typedef struct {
    int accountNumber;
    char name[50];
    char address[100];
    char phone[15];
    char accountType[20];
    float balance;
    char creationDate[20];
    int isActive;
} Account;

typedef struct {
    int accountNumber;
    char transactionType[20];
    float amount;
    float balanceAfter;
    char date[20];
} Transaction;

Account accounts[MAX_ACCOUNTS];
int totalAccounts = 0;
int nextAccountNumber = 1001;

// Function prototypes
void clearScreen();
void pressEnterToContinue();
void getCurrentDate(char *buffer);
int isValidPhone(const char *phone);
int isValidName(const char *name);
void toUpperCase(char *str);
void displayHeader(const char *title);
int findAccount(int accNum);
void saveAccounts();
void loadAccounts();

// Core Functions
void createAccount();
void depositMoney();
void withdrawMoney();
void checkBalance();
void displayAllAccounts();
void searchAccount();
void updateAccount();
void deleteAccount();
void transferMoney();
void accountStatement();
void saveTransaction(int accNum, const char *type, float amount, float newBalance);

// Utility Functions
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pressEnterToContinue() {
    printf("\n\nPress Enter to continue...");
    getchar();
    getchar();
}

void getCurrentDate(char *buffer) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", tm_info);
}

int isValidPhone(const char *phone) {
    if (strlen(phone) < 10) return 0;
    for (int i = 0; phone[i]; i++) {
        if (!isdigit(phone[i]) && phone[i] != '-' && phone[i] != '+' && phone[i] != ' ')
            return 0;
    }
    return 1;
}

int isValidName(const char *name) {
    if (strlen(name) < 2) return 0;
    for (int i = 0; name[i]; i++) {
        if (!isalpha(name[i]) && name[i] != ' ')
            return 0;
    }
    return 1;
}

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void displayHeader(const char *title) {
    clearScreen();
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║          PROFESSIONAL BANK MANAGEMENT SYSTEM v2.0              ║\n");
    printf("╠════════════════════════════════════════════════════════════════╣\n");
    printf("║  %-60s║\n", title);
    printf("╚════════════════════════════════════════════════════════════════╝\n\n");
}

int findAccount(int accNum) {
    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].accountNumber == accNum && accounts[i].isActive)
            return i;
    }
    return -1;
}

void saveAccounts() {
    FILE *fp = fopen(FILENAME, "wb");
    if (fp == NULL) {
        printf("Error saving accounts!\n");
        return;
    }
    fwrite(&totalAccounts, sizeof(int), 1, fp);
    fwrite(&nextAccountNumber, sizeof(int), 1, fp);
    fwrite(accounts, sizeof(Account), totalAccounts, fp);
    fclose(fp);
}

void loadAccounts() {
    FILE *fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        return; // File doesn't exist yet
    }
    fread(&totalAccounts, sizeof(int), 1, fp);
    fread(&nextAccountNumber, sizeof(int), 1, fp);
    fread(accounts, sizeof(Account), totalAccounts, fp);
    fclose(fp);
}

void saveTransaction(int accNum, const char *type, float amount, float newBalance) {
    FILE *fp = fopen("transactions.dat", "ab");
    if (fp == NULL) return;
    
    Transaction trans;
    trans.accountNumber = accNum;
    strcpy(trans.transactionType, type);
    trans.amount = amount;
    trans.balanceAfter = newBalance;
    getCurrentDate(trans.date);
    
    fwrite(&trans, sizeof(Transaction), 1, fp);
    fclose(fp);
}

void createAccount() {
    displayHeader("CREATE NEW ACCOUNT");
    
    if (totalAccounts >= MAX_ACCOUNTS) {
        printf("❌ Account limit reached! Cannot create more accounts.\n");
        pressEnterToContinue();
        return;
    }
    
    Account newAcc;
    newAcc.accountNumber = nextAccountNumber++;
    newAcc.isActive = 1;
    
    printf("Account Number (Auto-generated): %d\n\n", newAcc.accountNumber);
    
    // Get account holder name
    while (1) {
        printf("Enter Account Holder Name: ");
        fgets(newAcc.name, sizeof(newAcc.name), stdin);
        newAcc.name[strcspn(newAcc.name, "\n")] = 0;
        
        if (isValidName(newAcc.name)) {
            toUpperCase(newAcc.name);
            break;
        }
        printf("❌ Invalid name! Use only alphabets.\n");
    }
    
    // Get address
    printf("Enter Address: ");
    fgets(newAcc.address, sizeof(newAcc.address), stdin);
    newAcc.address[strcspn(newAcc.address, "\n")] = 0;
    
    // Get phone number
    while (1) {
        printf("Enter Phone Number: ");
        fgets(newAcc.phone, sizeof(newAcc.phone), stdin);
        newAcc.phone[strcspn(newAcc.phone, "\n")] = 0;
        
        if (isValidPhone(newAcc.phone)) break;
        printf("❌ Invalid phone number! Use at least 10 digits.\n");
    }
    
    // Get account type
    int typeChoice;
    printf("\nSelect Account Type:\n");
    printf("1. Savings Account\n");
    printf("2. Current Account\n");
    printf("3. Fixed Deposit\n");
    printf("Enter choice (1-3): ");
    scanf("%d", &typeChoice);
    getchar();
    
    switch (typeChoice) {
        case 1: strcpy(newAcc.accountType, "SAVINGS"); break;
        case 2: strcpy(newAcc.accountType, "CURRENT"); break;
        case 3: strcpy(newAcc.accountType, "FIXED DEPOSIT"); break;
        default: strcpy(newAcc.accountType, "SAVINGS");
    }
    
    // Get initial balance
    while (1) {
        printf("Enter Initial Deposit (Minimum %.2f): ", MIN_BALANCE);
        scanf("%f", &newAcc.balance);
        getchar();
        
        if (newAcc.balance >= MIN_BALANCE) break;
        printf("❌ Minimum balance requirement not met!\n");
    }
    
    getCurrentDate(newAcc.creationDate);
    
    accounts[totalAccounts++] = newAcc;
    saveAccounts();
    saveTransaction(newAcc.accountNumber, "ACCOUNT CREATED", newAcc.balance, newAcc.balance);
    
    printf("\n✅ Account created successfully!\n");
    printf("═══════════════════════════════════════\n");
    printf("Account Number: %d\n", newAcc.accountNumber);
    printf("Account Holder: %s\n", newAcc.name);
    printf("Account Type: %s\n", newAcc.accountType);
    printf("Initial Balance: ₹%.2f\n", newAcc.balance);
    printf("═══════════════════════════════════════\n");
    
    pressEnterToContinue();
}

void depositMoney() {
    displayHeader("DEPOSIT MONEY");
    
    int accNum;
    float amount;
    
    printf("Enter Account Number: ");
    scanf("%d", &accNum);
    getchar();
    
    int index = findAccount(accNum);
    if (index == -1) {
        printf("❌ Account not found!\n");
        pressEnterToContinue();
        return;
    }
    
    printf("\nAccount Holder: %s\n", accounts[index].name);
    printf("Current Balance: ₹%.2f\n\n", accounts[index].balance);
    
    printf("Enter amount to deposit: ₹");
    scanf("%f", &amount);
    getchar();
    
    if (amount <= 0) {
        printf("❌ Invalid amount!\n");
        pressEnterToContinue();
        return;
    }
    
    accounts[index].balance += amount;
    saveAccounts();
    saveTransaction(accNum, "DEPOSIT", amount, accounts[index].balance);
    
    printf("\n✅ Deposit successful!\n");
    printf("═══════════════════════════════════════\n");
    printf("Amount Deposited: ₹%.2f\n", amount);
    printf("New Balance: ₹%.2f\n", accounts[index].balance);
    printf("═══════════════════════════════════════\n");
    
    pressEnterToContinue();
}

void withdrawMoney() {
    displayHeader("WITHDRAW MONEY");
    
    int accNum;
    float amount;
    
    printf("Enter Account Number: ");
    scanf("%d", &accNum);
    getchar();
    
    int index = findAccount(accNum);
    if (index == -1) {
        printf("❌ Account not found!\n");
        pressEnterToContinue();
        return;
    }
    
    printf("\nAccount Holder: %s\n", accounts[index].name);
    printf("Current Balance: ₹%.2f\n\n", accounts[index].balance);
    
    printf("Enter amount to withdraw: ₹");
    scanf("%f", &amount);
    getchar();
    
    if (amount <= 0) {
        printf("❌ Invalid amount!\n");
        pressEnterToContinue();
        return;
    }
    
    if (accounts[index].balance - amount < MIN_BALANCE) {
        printf("❌ Insufficient balance! Minimum balance of ₹%.2f must be maintained.\n", MIN_BALANCE);
        pressEnterToContinue();
        return;
    }
    
    accounts[index].balance -= amount;
    saveAccounts();
    saveTransaction(accNum, "WITHDRAWAL", amount, accounts[index].balance);
    
    printf("\n✅ Withdrawal successful!\n");
    printf("═══════════════════════════════════════\n");
    printf("Amount Withdrawn: ₹%.2f\n", amount);
    printf("New Balance: ₹%.2f\n", accounts[index].balance);
    printf("═══════════════════════════════════════\n");
    
    pressEnterToContinue();
}

void checkBalance() {
    displayHeader("CHECK BALANCE");
    
    int accNum;
    printf("Enter Account Number: ");
    scanf("%d", &accNum);
    getchar();
    
    int index = findAccount(accNum);
    if (index == -1) {
        printf("❌ Account not found!\n");
        pressEnterToContinue();
        return;
    }
    
    printf("\n╔════════════════════════════════════════════════════════════════╗\n");
    printf("║                      ACCOUNT DETAILS                           ║\n");
    printf("╠════════════════════════════════════════════════════════════════╣\n");
    printf("║ Account Number    : %-42d║\n", accounts[index].accountNumber);
    printf("║ Account Holder    : %-42s║\n", accounts[index].name);
    printf("║ Account Type      : %-42s║\n", accounts[index].accountType);
    printf("║ Phone Number      : %-42s║\n", accounts[index].phone);
    printf("║ Address           : %-42s║\n", accounts[index].address);
    printf("║ Creation Date     : %-42s║\n", accounts[index].creationDate);
    printf("║ Current Balance   : ₹%-41.2f║\n", accounts[index].balance);
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    
    pressEnterToContinue();
}

void displayAllAccounts() {
    displayHeader("ALL ACCOUNTS");
    
    if (totalAccounts == 0) {
        printf("No accounts found!\n");
        pressEnterToContinue();
        return;
    }
    
    printf("%-12s %-30s %-15s %-12s\n", "Acc. No.", "Name", "Type", "Balance");
    printf("─────────────────────────────────────────────────────────────────────\n");
    
    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].isActive) {
            printf("%-12d %-30s %-15s ₹%-11.2f\n",
                   accounts[i].accountNumber,
                   accounts[i].name,
                   accounts[i].accountType,
                   accounts[i].balance);
        }
    }
    
    pressEnterToContinue();
}

void searchAccount() {
    displayHeader("SEARCH ACCOUNT");
    
    char searchName[50];
    printf("Enter account holder name to search: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = 0;
    toUpperCase(searchName);
    
    int found = 0;
    printf("\n%-12s %-30s %-15s %-12s\n", "Acc. No.", "Name", "Type", "Balance");
    printf("─────────────────────────────────────────────────────────────────────\n");
    
    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].isActive && strstr(accounts[i].name, searchName) != NULL) {
            printf("%-12d %-30s %-15s ₹%-11.2f\n",
                   accounts[i].accountNumber,
                   accounts[i].name,
                   accounts[i].accountType,
                   accounts[i].balance);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No accounts found matching '%s'\n", searchName);
    }
    
    pressEnterToContinue();
}

void updateAccount() {
    displayHeader("UPDATE ACCOUNT");
    
    int accNum;
    printf("Enter Account Number: ");
    scanf("%d", &accNum);
    getchar();
    
    int index = findAccount(accNum);
    if (index == -1) {
        printf("❌ Account not found!\n");
        pressEnterToContinue();
        return;
    }
    
    printf("\nCurrent Details:\n");
    printf("Name: %s\n", accounts[index].name);
    printf("Phone: %s\n", accounts[index].phone);
    printf("Address: %s\n\n", accounts[index].address);
    
    printf("What would you like to update?\n");
    printf("1. Phone Number\n");
    printf("2. Address\n");
    printf("3. Both\n");
    printf("Enter choice: ");
    
    int choice;
    scanf("%d", &choice);
    getchar();
    
    if (choice == 1 || choice == 3) {
        printf("Enter new phone number: ");
        fgets(accounts[index].phone, sizeof(accounts[index].phone), stdin);
        accounts[index].phone[strcspn(accounts[index].phone, "\n")] = 0;
    }
    
    if (choice == 2 || choice == 3) {
        printf("Enter new address: ");
        fgets(accounts[index].address, sizeof(accounts[index].address), stdin);
        accounts[index].address[strcspn(accounts[index].address, "\n")] = 0;
    }
    
    saveAccounts();
    printf("\n✅ Account updated successfully!\n");
    pressEnterToContinue();
}

void deleteAccount() {
    displayHeader("DELETE ACCOUNT");
    
    int accNum;
    printf("Enter Account Number to delete: ");
    scanf("%d", &accNum);
    getchar();
    
    int index = findAccount(accNum);
    if (index == -1) {
        printf("❌ Account not found!\n");
        pressEnterToContinue();
        return;
    }
    
    printf("\nAccount Details:\n");
    printf("Account Number: %d\n", accounts[index].accountNumber);
    printf("Name: %s\n", accounts[index].name);
    printf("Balance: ₹%.2f\n\n", accounts[index].balance);
    
    printf("⚠️  WARNING: This action cannot be undone!\n");
    printf("Type 'DELETE' to confirm: ");
    
    char confirm[20];
    fgets(confirm, sizeof(confirm), stdin);
    confirm[strcspn(confirm, "\n")] = 0;
    
    if (strcmp(confirm, "DELETE") == 0) {
        accounts[index].isActive = 0;
        saveAccounts();
        printf("\n✅ Account deleted successfully!\n");
    } else {
        printf("\n❌ Account deletion cancelled.\n");
    }
    
    pressEnterToContinue();
}

void transferMoney() {
    displayHeader("TRANSFER MONEY");
    
    int fromAcc, toAcc;
    float amount;
    
    printf("Enter your Account Number: ");
    scanf("%d", &fromAcc);
    getchar();
    
    int fromIndex = findAccount(fromAcc);
    if (fromIndex == -1) {
        printf("❌ Source account not found!\n");
        pressEnterToContinue();
        return;
    }
    
    printf("Current Balance: ₹%.2f\n\n", accounts[fromIndex].balance);
    
    printf("Enter recipient Account Number: ");
    scanf("%d", &toAcc);
    getchar();
    
    int toIndex = findAccount(toAcc);
    if (toIndex == -1) {
        printf("❌ Recipient account not found!\n");
        pressEnterToContinue();
        return;
    }
    
    printf("Recipient: %s\n\n", accounts[toIndex].name);
    
    printf("Enter amount to transfer: ₹");
    scanf("%f", &amount);
    getchar();
    
    if (amount <= 0) {
        printf("❌ Invalid amount!\n");
        pressEnterToContinue();
        return;
    }
    
    if (accounts[fromIndex].balance - amount < MIN_BALANCE) {
        printf("❌ Insufficient balance!\n");
        pressEnterToContinue();
        return;
    }
    
    accounts[fromIndex].balance -= amount;
    accounts[toIndex].balance += amount;
    saveAccounts();
    
    saveTransaction(fromAcc, "TRANSFER OUT", amount, accounts[fromIndex].balance);
    saveTransaction(toAcc, "TRANSFER IN", amount, accounts[toIndex].balance);
    
    printf("\n✅ Transfer successful!\n");
    printf("═══════════════════════════════════════\n");
    printf("Amount Transferred: ₹%.2f\n", amount);
    printf("Your New Balance: ₹%.2f\n", accounts[fromIndex].balance);
    printf("═══════════════════════════════════════\n");
    
    pressEnterToContinue();
}

void accountStatement() {
    displayHeader("ACCOUNT STATEMENT");
    
    int accNum;
    printf("Enter Account Number: ");
    scanf("%d", &accNum);
    getchar();
    
    int index = findAccount(accNum);
    if (index == -1) {
        printf("❌ Account not found!\n");
        pressEnterToContinue();
        return;
    }
    
    printf("\nAccount Holder: %s\n", accounts[index].name);
    printf("Account Number: %d\n\n", accNum);
    
    FILE *fp = fopen("transactions.dat", "rb");
    if (fp == NULL) {
        printf("No transactions found.\n");
        pressEnterToContinue();
        return;
    }
    
    Transaction trans;
    int found = 0;
    
    printf("%-20s %-20s %-12s %-15s\n", "Date", "Type", "Amount", "Balance After");
    printf("─────────────────────────────────────────────────────────────────────\n");
    
    while (fread(&trans, sizeof(Transaction), 1, fp)) {
        if (trans.accountNumber == accNum) {
            printf("%-20s %-20s ₹%-11.2f ₹%-14.2f\n",
                   trans.date,
                   trans.transactionType,
                   trans.amount,
                   trans.balanceAfter);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No transactions found for this account.\n");
    }
    
    fclose(fp);
    pressEnterToContinue();
}

int main() {
    loadAccounts();
    int choice;
    
    while (1) {
        clearScreen();
        printf("\n");
        printf("╔════════════════════════════════════════════════════════════════╗\n");
        printf("║          PROFESSIONAL BANK MANAGEMENT SYSTEM v2.0              ║\n");
        printf("╠════════════════════════════════════════════════════════════════╣\n");
        printf("║  1.  Create New Account                                        ║\n");
        printf("║  2.  Deposit Money                                             ║\n");
        printf("║  3.  Withdraw Money                                            ║\n");
        printf("║  4.  Check Balance                                             ║\n");
        printf("║  5.  Display All Accounts                                      ║\n");
        printf("║  6.  Search Account                                            ║\n");
        printf("║  7.  Update Account                                            ║\n");
        printf("║  8.  Delete Account                                            ║\n");
        printf("║  9.  Transfer Money                                            ║\n");
        printf("║  10. Account Statement                                         ║\n");
        printf("║  0.  Exit                                                      ║\n");
        printf("╚════════════════════════════════════════════════════════════════╝\n\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: displayAllAccounts(); break;
            case 6: searchAccount(); break;
            case 7: updateAccount(); break;
            case 8: deleteAccount(); break;
            case 9: transferMoney(); break;
            case 10: accountStatement(); break;
            case 0:
                printf("\n✅ Thank you for using our Bank Management System!\n");
                printf("   Goodbye! 👋\n\n");
                exit(0);
            default:
                printf("❌ Invalid choice! Please try again.\n");
                pressEnterToContinue();
        }
    }
    
    return 0;
}