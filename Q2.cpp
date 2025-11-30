#include <stdio.h>
#include <string.h>

#define MAX 100
#define MAX_TRANS 50

typedef struct {
    float amount;
    char type[20];
    char date[20];
} Transaction;

typedef struct {
    int accNo;
    char name[50];
    char type[20];
    float balance;
    char creationDate[20];
    char lastTransDate[20];
    Transaction history[MAX_TRANS];
    int transCount;
} Account;

Account acc[MAX];
int count = 0;

float minBalance(const char t[]) {
    if(strcmp(t,"Savings")==0) return 1000;
    if(strcmp(t,"Current")==0) return 5000;
    return 10000;
}

float interestRate(const char t[]) {
    if(strcmp(t,"Savings")==0) return 4;
    if(strcmp(t,"Fixed")==0) return 7;
    return 0;
}

int search(int no) {
    for(int i=0;i<count;i++)
        if(acc[i].accNo == no)
            return i;
    return -1;
}

void addTransaction(int i, float amt, const char* type) {
    if(acc[i].transCount >= MAX_TRANS) return;
    Transaction* t = &acc[i].history[acc[i].transCount++];
    t->amount = amt;
    strcpy(t->type, type);
    printf("Enter Transaction Date (DD-MM-YYYY): ");
    scanf("%19s", t->date);
    strcpy(acc[i].lastTransDate, t->date);
}

void create() {
    if(count >= MAX) return;
    printf("Enter Account Number: ");
    scanf("%d",&acc[count].accNo);
    printf("Enter Name: ");
    scanf(" %[^\n]", acc[count].name);
    int ch;
    printf("1.Savings 2.Current 3.Fixed: ");
    scanf("%d",&ch);

    if(ch==1) strcpy(acc[count].type,"Savings");
    else if(ch==2) strcpy(acc[count].type,"Current");
    else strcpy(acc[count].type,"Fixed");

    acc[count].balance = minBalance(acc[count].type);
    printf("Enter Account Creation Date (DD-MM-YYYY): ");
    scanf("%19s", acc[count].creationDate);
    strcpy(acc[count].lastTransDate, acc[count].creationDate);
    acc[count].transCount = 0;
    count++;
}

void deposit() {
    int no, i;
    float amt;
    printf("Enter Account No: ");
    scanf("%d",&no);
    i = search(no);
    if(i < 0) return;
    printf("Enter Amount: ");
    scanf("%f",&amt);
    acc[i].balance += amt;
    addTransaction(i, amt, "Deposit");
}

void withdraw() {
    int no, i;
    float amt;
    printf("Enter Account No: ");
    scanf("%d",&no);
    i = search(no);
    if(i < 0) return;
    printf("Enter Amount: ");
    scanf("%f",&amt);
    if(acc[i].balance - amt < minBalance(acc[i].type)) {
        printf("Below minimum balance.\n");
        return;
    }
    acc[i].balance -= amt;
    addTransaction(i, amt, "Withdrawal");
}

void show() {
    int no, i;
    printf("Enter Account No: ");
    scanf("%d",&no);
    i = search(no);
    if(i < 0) return;
    printf("\nName: %s\nAcc No: %d\nType: %s\nBalance: %.2f\nCreated: %s\nLast Transaction: %s\n",
    acc[i].name, acc[i].accNo, acc[i].type,
    acc[i].balance, acc[i].creationDate, acc[i].lastTransDate);
    printf("\nTransaction History:\n");
    for(int j=0;j<acc[i].transCount;j++)
        printf("%s: %.2f on %s\n",
               acc[i].history[j].type,
               acc[i].history[j].amount,
               acc[i].history[j].date);
}

void calcInterest() {
    int no, i;
    printf("Enter Account No: ");
    scanf("%d",&no);
    i = search(no);
    if(i < 0) return;
    float rate = interestRate(acc[i].type);
    float interest = acc[i].balance * rate / 100.0;
    printf("Interest: %.2f\n", interest);
}

int main() {
    int ch;
    do {
        printf("\n1.Create Account\n2.Deposit\n3.Withdraw\n4.Show Account\n5.Calculate Interest\n6.Exit\nEnter Choice: ");
        scanf("%d",&ch);
        if(ch==1) create();
        else if(ch==2) deposit();
        else if(ch==3) withdraw();
        else if(ch==4) show();
        else if(ch==5) calcInterest();
    } while(ch != 6);
    return 0;
}

