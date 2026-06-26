#include <stdio.h>
#include <stdlib.h>

struct Account
{
    int accNo;
    char name[50];
    float balance;
};

int main()
{
    struct Account a;
    FILE *fp;
    int choice, acc;
    float amount;

    while(1)
    {
        printf("\n1. Create Account");
        printf("\n2. Deposit");
        printf("\n3. Withdraw");
        printf("\n4. Balance Enquiry");
        printf("\n5. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                fp = fopen("bank.dat", "ab");

                printf("Enter Account Number: ");
                scanf("%d", &a.accNo);

                printf("Enter Name: ");
                scanf("%s", a.name);

                printf("Enter Initial Balance: ");
                scanf("%f", &a.balance);

                fwrite(&a, sizeof(a), 1, fp);
                fclose(fp);
                break;

            case 2:
                printf("Enter Account Number: ");
                scanf("%d", &acc);

                printf("Enter Amount: ");
                scanf("%f", &amount);

                fp = fopen("bank.dat", "rb+");

                while(fread(&a, sizeof(a), 1, fp))
                {
                    if(a.accNo == acc)
                    {
                        a.balance += amount;
                        fseek(fp, -sizeof(a), SEEK_CUR);
                        fwrite(&a, sizeof(a), 1, fp);
                        break;
                    }
                }

                fclose(fp);
                break;

            case 3:
                printf("Enter Account Number: ");
                scanf("%d", &acc);

                printf("Enter Amount: ");
                scanf("%f", &amount);

                fp = fopen("bank.dat", "rb+");

                while(fread(&a, sizeof(a), 1, fp))
                {
                    if(a.accNo == acc)
                    {
                        if(a.balance >= amount)
                        {
                            a.balance -= amount;
                            fseek(fp, -sizeof(a), SEEK_CUR);
                            fwrite(&a, sizeof(a), 1, fp);
                        }
                        else
                        {
                            printf("Insufficient Balance");
                        }
                        break;
                    }
                }

                fclose(fp);
                break;

            case 4:
                printf("Enter Account Number: ");
                scanf("%d", &acc);

                fp = fopen("bank.dat", "rb");

                while(fread(&a, sizeof(a), 1, fp))
                {
                    if(a.accNo == acc)
                    {
                        printf("\nAccount Number: %d", a.accNo);
                        printf("\nName: %s", a.name);
                        printf("\nBalance: %.2f\n", a.balance);
                        break;
                    }
                }

                fclose(fp);
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid Choice");
        }
    }

    return 0;
}