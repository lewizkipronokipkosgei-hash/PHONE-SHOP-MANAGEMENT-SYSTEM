#include<stdio.h>
int main ()
int pin =1234;
int enteredPin;
int choice;
int newPin;
float balance=10000;
float amount;

printf("=================================\n");
printf("      WELCOME    TO      MIGINGO   ATM    SYSTEM\n");
printf("====================================\n");

printf("Enter  your  PIN:");
scanf("%d" , &enteredPin);

if(enteredPin!=pin){
    printf("Incorrect   PIN!Access Denied.\n");
    return 0;
}
printf("\nLogin  Successful!\n");
do {
    printf("\n=================================\n");
    printf("  ATM   MENU\n");
    printf("===================================\n");
    printf("1. Check  Balance\n");
    printf("2. Deposit  Money\n");
    printf("3.Withdraw  Money");
    printf("4. Change  PIN\n");
    printf("5. Exit\n");
    printf("====================================\n");

    printf("Enter  Your  Choice:");
    scanf("%d", &choice);

    switch (choice) {
case 1:
    printf("\n Your Balance is:ksh%.2f\n", balance);
    break;
case 2:
    printf("\nEnter Amount  to Deposit:ksh");
    scanf("%f" ,&amount);

    if(amount>0){
        balance +=amount;
        printf("Deposit  Successful!\n");
        printf("New  Balance:ksh%.2f\n", balance);
    }
    else{
        printf("Invalid  Deposit Amount!\n");
    }
    break;
case 3:
    printf("Enter  Amount  to withdraw :ksh");
    scanf("%f", &amout);

    if(amount> 0&&amount<=balance){
        balance-= amount;
        printf("Withdrawal  Successful!\n");
        printf("Remaining  balance :ksh%.2f\n" ,balance);

    }
    else {
        printf("Invalid  Amount or Insufficient Funds!\n");
    }
    break ;
case 4:
    printf("\n Enter New PIN:");
    scanf("%d", &newPin);

    if (newPin>=1000 && newPin<=9999){
        pin=newPin;
        printf("PIN Changed successfully!\n");

    }
    else {
        printf("PIN must contain 4 digits!n");

    }
    break;
case 5:
    printf("\nThank You For Using  our ATM!\n");
    break;

default:
    printf("\n Invalid  Choice !Try Again")
    }
    while (choice!=5);
    return 0;
}

