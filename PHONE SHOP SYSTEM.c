#include <stdio.h>
#include <string.h>

int main()
{
    int choice;
    int phoneCount=0;
    int i, quantity;
    int phoneID[100];
    char phoneName[100][50];
    float phonePrice[100];
    int phoneStock[100];
    float totalSales=0;

    do{

        printf("\n=========================\n");
        printf("      PHONE      SHOP     MANAGEMENT    SYSTEM\n");
        printf("1. Add  New  Phone\n");
        printf(" 2. View  Phone  Stock\n");
        printf("3. Sell Phone \n");
        printf("4. View  Total Sales\n");
        printf("5.Search Phone\n");
        printf("6. Exit\n");
        printf("===============================\n");

        printf("Enter  your Choice:");
        scanf("%d", &choice);

        switch (choice){
    case 1:
        if (phoneCount<100){
            printf("\n Enter phoneID:");
            scanf("%d",&phoneID[phoneCount]);

            printf("\nEnter  phone Name:");
            scanf("%[^\n]", phoneName[phoneCount]);

            printf("\nEnter  phone Price:");
            scanf("%f", &phonePrice[phoneCount]);

            printf("Enter  Quantity:");
            scanf("%d", &phoneStock[phoneCount]);

            phoneCount++;

            printf("\n Phone Added Successfully!\n");

        }
        else {
            printf("Phone storage is full!\n");

        }
        break ;
    case 2 :
        printf("\n==========PHONE   STOCK========");
        if (phoneCount==0){
            printf("No Phones  Available.\n");

        }
        for (i=0; i<phoneCount; i++){
            printf("\nPhone ID:%d\n", phoneID[i]);
            printf("Phone  Name:%s\n", phoneName[i]);
            printf("Price :ksh%.2f\n", phoneStock[i]);
            printf("Quantity :%d\n", phoneStock[i]);

        }
        break;
    case 3:
        printf("\n Enter  PhoneID to sell:");
        scanf("%d", &quantity);

        for(i=0;i<phoneCount;i++){
            if (phoneID[i]==quantity){
                printf("Enter quantity to sell:");
                scanf("%d" ,&quantity);

                if (quantity>0&& quantity<=phoneStock[i]){
                    phoneStock[i]-=quantity;
                    totalSales+=quantity*phonePrice[i];

                    printf("\nSale  Successful!\n");
                    printf("Total  Cost:ksh%.2f\n", quantity*phonePrice[i]);

                }
                else {
                    printf("Invalid  quantity  or Insufficient  Stock!\n");

                }
                break ;

            }
        }
        if(i== phoneCount){
            printf("Phone Not Found!\n");

        }
        break;
    case 4:
        printf("\n =========SALES    REPORT==========\n");
        printf("Total  Sales:ksh %.2f\n", totalSales);

        break;

    case 5:
        printf("\nEnter  phone ID to search:");
        scanf("%d", &quantity);

        for (i=0;i<phoneCount; i++){
            if( phoneID[i]==quantity){
                printf("\n Phone Found!\n");
                printf("Name :%s\n", phoneName[i]);
                printf("Price: ksh %.2f\n", phonePrice[i]);
                printf("Stock: %d\n", phoneStock[i]);

                break;
            }
        }
        if (i==phoneCount){
            printf("Phone  Not  Found!\n");

        }
        break;
    case 6:
        printf("\n Thank you for using our system!\n");
        break;

    default:
        printf("Invalid Choice!Try Again.\n");


        }
    }
    while (choice!=6);
    return 0;

}

