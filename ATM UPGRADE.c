#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define MAX_ACCOUNTS 100
#define ACCOUNT_FILE "accounts.dat"
#define HISTORY_FILE "transactions.txt"
#define  ADMIN_PIN "9090"

typedef struct {
    char name[50];
    int accountNumber;
    char pin[5];
    double balance;

} Account;
Account accounts[MAX_ACCOUNTS];
int totalAccounts=0;
 int failedAttempts[MAX_ACCOUNTS]={0};
    int blocked[MAX_ACCOUNTS] ={0};


// Function  Declaration
void loadAccounts ();
void saveAccounts ();
void registerAccount();
void login();
void atmMenu(int index);
void checkBalance(int index);
void adminLogin();
void adminMenu();
void viewCustomers();
void searchCustomer();
void viewTotalBalance();
void viewAllTransactions();
void blockAccount();
void deposit(int index);
void withdraw(int index);
void transfer(int index);
void changePin (int index);
void accountDetails(int index);
void  transactionHistory(int index);
void recordTransaction(int accNo, const char*type, double amount, double balance);
int findAccount(int accNo);
int readInt (const char*message);
void readText(const char*message, char*text,int size);
double readAmount(const char*message);
void readPin(char*pin);
int validPin(const char*pin);

// READ AN INTEGER SAFELY
int readInt(const char * message){
    char input[100];
    char *end;
    long value;

    while (1){
        printf("%s", message);
                if (fgets (input ,sizeof(input),stdin)==NULL)
                    return 0;

                    value =strtol(input ,&end, 10);
                    if (end!=input&&(*end=='\n' ||*end =='\0'))
                        return (int) value;

                    printf("Invalid input.Try Again.\n");


    }
}
// READ  A POSITIVE  MONEY  AMOUNT
double readAmount(const char*message){
    char input[100];
    char*end;
    double value;

    while (1){
        printf("%s", message);
        if (fgets(input, sizeof(input),stdin)==NULL)
            return 0;

        value =strtod(input ,&end);

        if(end !=input&&(*end=='\n'||*end =='\0')&&value>0)
            return value;

        value=strtod(input,&end);

        if (end!=input &&(*end =='\n' ||*end=='\0')&&value>0)
            return value;

        printf("Enter a valid Amount greater  than  zero.\n");

    }
}
// READ  CUSTOMER  NAME
void readText(const char*message, char*text, int size){
    printf("%s", message);
    fgets(text, size,stdin);
    text[strcspn(text,"\n")]='\0';
}
// VALIDATE  FOUR  DIGIT  PIN
int validPin(const char *pin){
    int i;

    if (strlen(pin) !=4)
        return 0;
    for (i=0;i<4;i++){
        if (pin[i]<'0'||pin[i]>'9')
            return 0;
    }
    return 1;
}
void readPin(char *pin){
    while (1){
        readText ("Enter  a 4-digit PIN:",pin ,5);

        if(validPin(pin))
            return;
        printf("PIN must contain exactly 4 digits.\n");


    }
}
// LOAD  SAVED  ACCOUNTS
void  loadAccounts(){
    FILE*file;
    file=fopen(ACCOUNT_FILE, "rb");

    if (file==NULL)
        return;

    totalAccounts=fread(accounts, sizeof (Account),MAX_ACCOUNTS,file);

    fclose(file);

}
// SAVE  ACCOUNTS
void saveAccounts(){
    FILE*file;

    file=fopen(ACCOUNT_FILE, "wb");

    if (file==NULL){
            printf("Error saving account information!\n");
    return ;


    }
    fwrite (accounts, sizeof(Account), totalAccounts,file);
    fclose (file);
}
// FIND  ACCOUNT  USING  ACCOUNT  NUMBER
int findAccount (int accNo) {
   int i;

   for (i=0; i<totalAccounts; i++){
        if(accounts[i].accountNumber==accNo)
        return i;


   }
   return -1;



}
// RECORD  TRANSACTIONS
void recordTransaction(int accNo, const char* type, double amount, double balance){
    FILE*file;
    time_t now;
    char date[30];
    struct tm * timeInfo;

    file=fopen (HISTORY_FILE, "a");
    if (file ==NULL){
            printf("Could Not Save Transaction History.\n");
    return;

    }
    now =time(NULL);
    timeInfo=localtime (&now);
    strftime(date, sizeof(date), "%Y-%m-%d-%H:%M:%S", timeInfo);
    fprintf(file," %d|%s|%s|%.2f|%.2f\n", accNo, date,type,amount,balance);

    fclose(file);

}
// REGISTER   A   NEW   CUSTOMER
void  registerAccount(){
    Account newAccount;
        int i,highest=100000;

        if(totalAccounts>=MAX_ACCOUNTS){
                printf("Maximum Number  of Accounts  Reached.\n");
        return;

        }
        printf("\n=========ACCOUNT   REGISTRATION===========\n");
        readText("Enter  Customer  Name:", newAccount. name, sizeof(newAccount.name));

        if(strlen(newAccount.name)==0){
                printf("Name  Cannot be Empty.\n");
        return;

        }
        for(i=0; i<totalAccounts;i++){
                if(accounts[i].accountNumber>highest)highest=accounts[i].accountNumber;

        }
        newAccount.accountNumber=highest +1;
        readPin(newAccount.pin);
        newAccount.balance=0.0;
        accounts[totalAccounts]=newAccount;
        totalAccounts++;

        saveAccounts();

        recordTransaction(newAccount.accountNumber, "ACCOUNT  OPENED", 0, newAccount.balance);

        printf("\n Account Registered  Successfully!\n");
        printf("Customer  Name :%s\n", newAccount.name);
        printf("Account  Number:%d\n",newAccount.accountNumber);
        printf("Opening Balance:ksh%.2f\n", newAccount.balance);


    }
    //LOGIN

    void login(){
        int accNo, index;
        char enteredPin[5];
        printf("\n==========CUSTOMER    LOGIN============\n");
        accNo=readInt("Enter  Account Number:");
        index= findAccount(accNo);

        if (index ==-1){
                printf("Account  Not  Found!\n");
        return;


        }
        readText("Enter  your PIN:", enteredPin, sizeof(enteredPin));
        if(strcmp(accounts[index].pin, enteredPin)==0){
                printf("\nLogin  Successful!\n");
        printf("Welcome ,%s\n", accounts[index].name);

        atmMenu(index);


        }
        else {
                printf("Incorrect  PIN!\n");

        }



    }

    // CHECK  BALNCE
    void checkBalance(int index){
        printf("\n==============ACCOUNT    BALANCE===============\n");
        printf("Available  Balance  :ksh%.2f\n",
        accounts[index].balance);

    }
    // DEPOSIT
    void deposit(int index){
        double amount;
        printf("\n=========DEPOSIT   MONEY===========\n");

        amount=readAmount("Enter  Deposit  Amount:ksh");
        accounts[index].balance+= amount;
        saveAccounts();
        recordTransaction(accounts[index].accountNumber, "DEPOSIT", amount,accounts[index].balance);

        printf("Deposit  Successful!\n");
        printf("New  Balance:ksh %.2f\n", accounts[index].balance);

    }
    // WITHDRAW
    void withdraw(int index){
        double amount;
        printf("\n ===========WITHDRAW    MONEY============\n");

        amount=readAmount("Enter withdrawal  amount:ksh");
        if (amount>accounts[index].balance){
                printf("Insufficient  Funds!\n");
        return;

        }
        accounts[index].balance-=amount;

        saveAccounts();
        recordTransaction(accounts[index].accountNumber, "WITHDRAWAL",amount, accounts[index].balance);

        printf("Withdrawal  Successful!\n");
        printf("Remaining  Balance:ksh %.2f\n", accounts[index].balance);
    }

    // TRANSFER  MONEY
    void transfer(int index){
        int  receiverNumber, receiverIndex;
        double amount;

        printf("\n===========MONEY  TRANSFER===========\n");
        receiverNumber=  readInt("Enter  receiver  Number:");
        receiverIndex=findAccount(receiverNumber);

        if (receiverIndex==-1){
                printf("Receiver Account does not Exist!\n");
        return;
        }
        if (receiverIndex==index){
                printf("You cannot  Transfer Money to yourself.\n");
        return;

        }
        accounts[index].balance-=amount;
        accounts[receiverIndex].balance+=amount;

        saveAccounts();
        recordTransaction(accounts[index].accountNumber, "TRASFER  SENT", amount,accounts[receiverIndex].balance);

        recordTransaction(accounts[receiverIndex].accountNumber, "TRANSFER  RECEIVED", amount,accounts[receiverIndex].balance);

        printf("Trasfer  Successful!\n");
        printf("Your New Balance:ksh%.2f\n",
        accounts[index].balance);

        }
        // CHANGE  PIN
        void changePin(int index){
            char oldPin [5];
            char newPin[5];

            printf("\n============CHANGE   PIN============\n");
            readText("Enter  current PIN:", oldPin, sizeof(oldPin));
            if  (strcmp(accounts[index].pin, oldPin)!=0){
                    printf("Incorrect  Current PIN!\n");
            return;

            }
            readPin(newPin);

            if(strcmp(oldPin,newPin)==0){
                  printf("New PIN Must be Different.\n");
            return;


            }
              strcpy(accounts[index].pin,newPin);

              saveAccounts();
              recordTransaction(accounts[index].accountNumber,"PIN  CHANGED", 0, accounts[index].balance);
              printf("PIN changed Successfully!\n");

        }
        // ADMIN LOGIN
        void adminLogin() {
            char pin[20];

            printf("=========ADMIN  LOGIN==========\n");
            readText("Enter  Admistrator PIN:",
                     pin, sizeof(pin));

                     if (strcmp(pin, ADMIN_PIN)==0){
                            printf("\nAdministrator  Login  Successful!\n");
                     adminMenu ();


                     }
                     else {
                        printf("Incorrect Administrator  PIN");

                     }
        }

        // VIEW  CUSTOMERS
        void viewCustomers(){
            int i;
            printf("\n=====REGISTERED    CUSTOMERS========\n");

            for (i=0; i<totalAccounts; i++){
                    printf("\n Name: %s\n", accounts[i].name);
            printf("Account :%d\n", accounts[i].accountNumber);
            printf("Balance:ksh %.2f\n", accounts[i].balance);


            }
            if (totalAccounts==0)
                printf("No Customers  Registered.\n");
        }

        // SEARCH  CUSTOMER
        void searchCustomer(){
            int accNo, index;

            accNo=readInt("Enter  Account Number:");
            index= findAccount(accNo);

            if(index==-1){
                printf("Customer not  Found!\n");
                return;

            }

            printf("\n Customer :%s\n", accounts[index].name);
            printf("Account  :%d\n", accounts[index].accountNumber);
            printf("Balance  :ksh %.2f\n", accounts[index]. balance);

        }

        //VIEW TOTAL BALANCE
        void viewTotalBalance(){
            int i;
            double total =0;

            for (i=0; i<totalAccounts;i++){
                total+=accounts[i].balance;

            }
            printf("\n Total  Customer  Balances:ksh %.2f\n", total);

        }

        //VIEW ALL TRANSACTIONS

        void viewAllTransactions(){
            FILE*file;
            char line[300];
            file=fopen (HISTORY_FILE, "r");

            if(file==NULL){
                    printf("No Transactions Available.\n");
            return;

            }
            printf("\n========ALL TRANSACTIONS========\n");
            while (fgets(line, sizeof(line), file)){
                printf("%s", line);

            }
            fclose(file);

        }

        // BLOCK  ACCOUNT
        void blockAccount()
        {
            int accNo, index,choice;
            accNo=readInt("Enter  Account  Number:");

            index=findAccount(accNo);

            if(index==-1){
            printf("Account Not Found!\n");
            return;

            }
            printf("1.Block  Account\n");
            printf("2. Unblock  Account\n");

            choice=readInt("Enter  Choice");

            if (choice==1){
                printf("Account  Blocked For this Session.\n");

            }
            else if (choice==2){
                blocked[index]=0;
                failedAttempts[index]=0;
                printf("Account  unblocked.\n");

            } else{
                printf("Invalid  Choice!\n");
            }
        }

        // ADMIN MENU
        void adminMenu(){
            int choice;

            do{
                    printf("\n====ADMIN   DASHBOARD======\n");
            printf("1. View  All Customers\n");
            printf("2. Search  Customer\n");
            printf("3. View Total Customer  Balances\n");
            printf("4. View  All Transactions\n");
            printf("5. Block or Unblock Account\n");
            printf("6. Logout!\n");

            choice =readInt("Enter  Choice:");

            switch (choice){
            case 1:
                viewCustomers();
                break;

            case 2:
                searchCustomer();
                break;

            case 3:
                viewTotalBalance();
                break;

            case 4:
                viewAllTransactions();
                break;

            case 5:
                blockAccount();
                break;

            case 6:
                printf("Admin  Logged  Out.\n");
                break;

            default:
                printf ("Invalid  Choice!\n");
            }

            }
            while (choice !=6);
        }


        // ACCOUNT  DETAILS
        void accountDetails(int index){
            printf("\n===========ACCOUNT   DETAILS==============\n");

            printf("Customer Name: %s\n", accounts[index].name);
            printf("Account  Balance:ksh %.2f\n", accounts[index].balance);

        }

        // TRANSACTION  HISTORY
        void transactionHistory(int index){
            FILE*file;
            char line[300];
            char search[30];

            sprintf(search, "%d|" , accounts[index].accountNumber);

            file= fopen(HISTORY_FILE, "r");

            printf("\n==========TRANSACTION     HISTORY==============\n");

            if (file==NULL){
                    printf("No Transaction  History  Available.\n");
            return;

            }
            while (fgets (line, sizeof(line), file) !=NULL){
                    if(strncmp(line, search, strlen(search))==0)
                    printf("%s", line);


            }
            fclose (file);


        }

        // ATM  MENU
        void atmMenu(int  index){
            int choice;

            do{
                printf("\n=========================================\n");
                printf("  SMART   BANK   ATM\n");
                printf("============================================\n");
                printf("1. Check  Balance \n");
                printf("2. Deposit  Money\n");
                printf("3. Transfer   Money\n");
                printf("4. Transaction  History\n");
                printf("5. Change  PIN\n");
                printf("6. Account  Details\n");
                printf("7. Account  Details\n");
                printf("8. Logout\n");
                printf("======================================\n");

                choice=readInt("Enter  your  Choice:");

                switch (choice) {
                case 1:
                    checkBalance(index);
                     break ;

                case 2:
                    deposit(index);
                    break ;

                case 3:
                    withdraw (index);
                    break;

                    case 4:
                    transfer (index);
                    break;

                    case 5:
                        transactionHistory(index);
                        break;

                    case 6:
                        changePin(index);
                        break;

                    case 7:
                        accountDetails(index);
                        break;

                    case 8:
                        printf("You  have logged  out  successfully.\n");
                        break;

                    default:

                        printf("Invalid  Choice!Try  Again.\n");



                }


            }
            while (choice !=8);
        }

        //  MAIN  PROGRAM
        int main (){
            int choice;

            loadAccounts();

            printf("===============================\n");
            printf("    WELCOME  TO   SMART   BANK\n");
            printf("  ATM  MANAGEMENT    SYSTEM\n");
            printf("======================================\n");

            do {
                    printf("\n===========MAIN  MENU===========\n");
            printf("1. Register  New  Account \n");
            printf("2. Customer  Login\n");
            printf("3Administrator Login\n");
            printf("4. Exit\n");
            printf("===================================\n");

            choice=readInt("Enter  Your  Choice:");

            switch (choice){
            case 1:
                registerAccount();
                break;

            case 2:
                login();
                break;

            case 3:
                adminLogin();
                break;

            case 4:
                printf("Thank  you  for  using RAM  BANK!\n");
                break;

            default :
                printf("Invalid  Choice.Try  Again.\n");



            }


            }
            while (choice !=4);
            return 0;
        }








