#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char name[20];
    int bnk_num;
    float money;
    char file_name[20];
    struct node *link;
};

struct node *head = NULL;
int i = 100;  // account number start
FILE *fp, *ft;
char filename[20];

void creatbnkact();
struct node *display();
void withdraw(struct node *debit);
void addmoney(struct node *credit);
void transfer(struct node *mainacnt);
void history(struct node *result);

int main() {
    int choice, ch, n;
    struct node *result;

    printf("                    ==========================================\n");
    printf("                    |        WelCome To Sentinels Bank       |\n");
    printf("                    ==========================================\n");

    while (1) {
        printf("-------------------------------------\n");
        printf("|1.Create your bank account          |\n|2.Display your bank account status  |\n|3.Exit                              |\n");
        printf("-------------------------------------\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            creatbnkact();
            break;

        case 2:
            result = display();
            if (result == 0) {
                break;
            }
            if (result == NULL) {
                printf("Invalid bank account number\n");
                break;
            } else {
                printf("---------------------------------------------\n");
                printf("|Bank holder name: %s\n|Your Bank account number: %d\n|Your bank balance: %.2f\n", 
                       result->name, result->bnk_num, result->money);
                printf("---------------------------------------------\n");

                n = 1; // ✅ initialize loop control variable
                while (n) {
                    printf("\nEnter your choice:-\n");
                    printf("-------------------------------------\n");
                    printf("|1.Withdraw Money                   |\n|2.Deposit money                    |\n|3.Transfer money                   |\n|4.History                          |\n|5.Exit                             |\n");
                    printf("-------------------------------------\n");
                    printf("Enter: ");
                    scanf("%d", &ch);

                    switch (ch) {
                    case 1:
                        withdraw(result);
                        break;
                    case 2:
                        addmoney(result);
                        break;
                    case 3:
                        transfer(result);
                        break;
                    case 4:
                        history(result);
                        break;
                    case 5:
                        n = 0;
                        break;
                    default:
                        printf("\n-----------Invalid Choice------------\n");
                        break;
                    }
                }
            }
            break;

        case 3:
            return 0;

        default:
            printf("\n-----------Invalid Choice------------\n");
            break;
        }
    }
    return 0;
}

// create account
void creatbnkact() {
    struct node *bankact, *ptr;
    bankact = (struct node *)malloc(sizeof(struct node));

    printf("==========================================\n");
    printf("|         Create Your Bank Account       |\n");
    printf("==========================================\n");
    printf("Enter your name: ");
    scanf("%s", bankact->name);

    bankact->bnk_num = i;
    i++;
    printf("Your bank account number is: %d\n", bankact->bnk_num);

    printf("Deposit money to your newly created account: ");
    scanf("%f", &bankact->money);

    sprintf(filename, "%d.txt", bankact->bnk_num);  // ✅ fix
    strcpy(bankact->file_name, filename);

    fp = fopen(filename, "w");
    fprintf(fp, "1st deposit money: %.2f\n", bankact->money);
    fclose(fp);

    bankact->link = NULL;
    if (head == NULL) {
        head = bankact;
    } else {
        ptr = head;
        while (ptr->link != NULL) {
            ptr = ptr->link;
        }
        ptr->link = bankact;
    }
}

// display account
struct node *display() {
    struct node *temp, *Te = 0;
    int num;
    int flag = 0;

    if (head == NULL) {
        printf("----------No accounts exist----------\n");
        return Te;
    } else {
        temp = head;
        printf("Enter bank account number: ");
        scanf("%d", &num);  // ✅ fix type
        while (temp != NULL) {
            if (temp->bnk_num == num) {
                flag = 1;
                return temp;
            }
            temp = temp->link;
        }
    }
    if (flag == 0) {
        return NULL;
    }
    return NULL;
}

// withdraw
void withdraw(struct node *debit) {
    float deb;
    printf("Enter Amount for Withdrawal: ");
    scanf("%f", &deb);
    if (debit->money < deb) {
        printf("!!!!!!!!! Insufficient Balance !!!!!!!!!!\n");
    } else {
        debit->money -= deb;
        printf("%.2f debited successfully\n", deb);
        printf("Now Your Bank balance is: %.2f\n", debit->money);
        fp = fopen(debit->file_name, "a");
        fprintf(fp, "Withdrawn money: %.2f\n", deb);
        fclose(fp);
    }
}

// add money
void addmoney(struct node *credit) {
    float add;
    printf("Enter money you want to add: ");
    scanf("%f", &add);
    if (add < 0) {
        printf("Invalid money!\n");
    } else {
        credit->money += add;
        printf("%.2f successfully added. New Balance: %.2f\n", add, credit->money);
        fp = fopen(credit->file_name, "a");
        fprintf(fp, "Added money: %.2f\n", add);  // ✅ fix format
        fclose(fp);
    }
}

// transfer
void transfer(struct node *mainacnt) {
    float trnsmoney;
    int n, flag = 0;
    struct node *t = head;

    printf("Enter bank account number to transfer money: ");
    scanf("%d", &n);

    while (t != NULL) {
        if (t->bnk_num == n) {
            printf("Enter amount to transfer: ");
            scanf("%f", &trnsmoney);
            if (trnsmoney > mainacnt->money) {
                printf("Insufficient Balance\n");
            } else {
                mainacnt->money -= trnsmoney;
                t->money += trnsmoney;
                printf("%.2f transferred successfully\n", trnsmoney);

                fp = fopen(mainacnt->file_name, "a");
                fprintf(fp, "%.2f transferred to %d\n", trnsmoney, n);
                fclose(fp);

                ft = fopen(t->file_name, "a");
                fprintf(ft, "%.2f received from %d\n", trnsmoney, mainacnt->bnk_num);
                fclose(ft);
            }
            flag = 1;
        }
        t = t->link;
    }
    if (!flag) {
        printf("Bank account not found\n");
    }
}

// history
void history(struct node *result) {
    char value[1000];
    fp = fopen(result->file_name, "r");
    if (fp != NULL) {
        while (fgets(value, sizeof(value), fp) != NULL) {
            printf("%s", value);
        }
        fclose(fp);
    }
}
