#include <stdio.h>
#include <string.h>

#define MAX 200

typedef struct {
    int id;
    char name[50];
    char dept[20];
    char desig[20];
    float salary;
    int joinYear;
    char phone[20];
    char email[50];
} Employee;

Employee e[MAX];
int count = 0;
int currentYear = 2025;

void add() {
    if(count >= MAX) return;
    printf("ID: ");
    scanf("%d",&e[count].id);
    printf("Name: ");
    scanf(" %[^\n]",e[count].name);
    int ch;
    printf("Dept 1.IT 2.HR 3.Finance 4.Marketing 5.Operations: ");
    scanf("%d",&ch);
    if(ch==1) strcpy(e[count].dept,"IT");
    else if(ch==2) strcpy(e[count].dept,"HR");
    else if(ch==3) strcpy(e[count].dept,"Finance");
    else if(ch==4) strcpy(e[count].dept,"Marketing");
    else strcpy(e[count].dept,"Operations");
    printf("Designation 1.Intern 2.Junior 3.Senior 4.Manager 5.Director: ");
    scanf("%d",&ch);
    if(ch==1) strcpy(e[count].desig,"Intern");
    else if(ch==2) strcpy(e[count].desig,"Junior");
    else if(ch==3) strcpy(e[count].desig,"Senior");
    else if(ch==4) strcpy(e[count].desig,"Manager");
    else strcpy(e[count].desig,"Director");
    printf("Salary: ");
    scanf("%f",&e[count].salary);
    printf("Joining Year: ");
    scanf("%d",&e[count].joinYear);
    printf("Phone: ");
    scanf("%s",e[count].phone);
    printf("Email: ");
    scanf("%s",e[count].email);
    count++;
}

int experience(int i) {
    return currentYear - e[i].joinYear;
}

void show() {
    for(int i=0;i<count;i++)
        printf("%d %s %s %s %.2f %d Exp:%d %s %s\n",
        e[i].id,e[i].name,e[i].dept,e[i].desig,
        e[i].salary,e[i].joinYear,experience(i),e[i].phone,e[i].email);
}

void searchDept() {
    char d[20];
    printf("Dept: ");
    scanf("%s",d);
    for(int i=0;i<count;i++)
        if(strcmp(e[i].dept,d)==0)
            printf("%s %.2f Exp:%d\n",e[i].name,e[i].salary,experience(i));
}

void searchDesig() {
    char d[20];
    printf("Designation: ");
    scanf("%s",d);
    for(int i=0;i<count;i++)
        if(strcmp(e[i].desig,d)==0)
            printf("%s %.2f Exp:%d\n",e[i].name,e[i].salary,experience(i));
}

void searchExp() {
    int x;
    printf("Min Experience: ");
    scanf("%d",&x);
    for(int i=0;i<count;i++)
        if(experience(i)>=x)
            printf("%s %s %d years\n",e[i].name,e[i].desig,experience(i));
}

void deptSalaryStats() {
    char d[20];
    float sum=0; int n=0;
    printf("Dept: ");
    scanf("%s",d);
    for(int i=0;i<count;i++)
        if(strcmp(e[i].dept,d)==0){
            sum+=e[i].salary;
            n++;
        }
    if(n>0) printf("Avg Salary: %.2f\n",sum/n);
    else printf("No Employees Found\n");
}

void appraisal() {
    int id,per;
    printf("Employee ID: ");
    scanf("%d",&id);
    for(int i=0;i<count;i++){
        if(e[i].id==id){
            printf("Performance (5-15): ");
            scanf("%d",&per);
            float inc = e[i].salary * per/100.0;
            e[i].salary += inc;
            printf("Updated Salary: %.2f\n",e[i].salary);
            return;
        }
    }
    printf("Not Found\n");
}

void promotion() {
    for(int i=0;i<count;i++)
        if(experience(i)>3)
            printf("%s %s -> Eligible\n",e[i].name,e[i].desig);
}

int main() {
    int ch;
    do {
        printf("\n1.Add\n2.Show All\n3.Search Dept\n4.Search Designation\n5.Search Experience\n6.Dept Salary Stats\n7.Appraisal\n8.Promotion Eligible\n9.Exit\n");
        scanf("%d",&ch);
        if(ch==1) add();
        else if(ch==2) show();
        else if(ch==3) searchDept();
        else if(ch==4) searchDesig();
        else if(ch==5) searchExp();
        else if(ch==6) deptSalaryStats();
        else if(ch==7) appraisal();
        else if(ch==8) promotion();
    } while(ch!=9);
    return 0;
}

