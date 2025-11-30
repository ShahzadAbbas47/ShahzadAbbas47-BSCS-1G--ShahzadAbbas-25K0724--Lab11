#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char name[50];
    int roll;
    float marks[3];
    float total;
    float percentage;
    char grade[3];
    int rank;
} Student;

Student s[MAX];
int count = 0;

void calculate(int i) {
    s[i].total = s[i].marks[0] + s[i].marks[1] + s[i].marks[2];
    s[i].percentage = s[i].total / 3.0;
    if (s[i].percentage >= 90) strcpy(s[i].grade, "A+");
    else if (s[i].percentage >= 80) strcpy(s[i].grade, "A");
    else if (s[i].percentage >= 70) strcpy(s[i].grade, "B+");
    else if (s[i].percentage >= 60) strcpy(s[i].grade, "B");
    else if (s[i].percentage >= 50) strcpy(s[i].grade, "C");
    else strcpy(s[i].grade, "F");
}

void add() {
    if (count >= MAX) return;
    printf("Enter Name: ");
    scanf(" %[^\n]", s[count].name);
    printf("Enter Roll Number: ");
    scanf("%d", &s[count].roll);
    for (int i = 0; i < 3; i++) {
        do {
            printf("Enter Marks for Subject %d (0-100): ", i+1);
            scanf("%f", &s[count].marks[i]);
        } while (s[count].marks[i] < 0 || s[count].marks[i] > 100);
    }
    calculate(count);
    count++;
}

void rankStudents() {
    for (int i = 0; i < count; i++) s[i].rank = 1;
    for (int i = 0; i < count; i++)
        for (int j = 0; j < count; j++)
            if (s[j].percentage > s[i].percentage)
                s[i].rank++;
}

void display() {
    rankStudents();
    printf("\n%-10s %-10s %-10s %-10s %-10s %-10s %-5s\n","Name","Roll","M1","M2","M3","Percent","Rank");
    for (int i = 0; i < count; i++)
        printf("%-10s %-10d %-10.1f %-10.1f %-10.1f %-10.2f %-5d\n", s[i].name, s[i].roll,
        s[i].marks[0], s[i].marks[1], s[i].marks[2], s[i].percentage, s[i].rank);
}

void searchRoll() {
    int r, f = 0;
    printf("Enter Roll: ");
    scanf("%d", &r);
    for (int i = 0; i < count; i++) {
        if (s[i].roll == r) {
            printf("%s %d %.2f %s\n", s[i].name, s[i].roll, s[i].percentage, s[i].grade);
            f = 1;
        }
    }
    if (!f) printf("Not Found\n");
}

void searchName() {
    char n[50];
    int f = 0;
    printf("Enter Name: ");
    scanf(" %[^\n]", n);
    for (int i = 0; i < count; i++) {
        if (strcmp(s[i].name, n) == 0) {
            printf("%s %d %.2f %s\n", s[i].name, s[i].roll, s[i].percentage, s[i].grade);
            f = 1;
        }
    }
    if (!f) printf("Not Found\n");
}

void findByGrade() {
    char g[3];
    int f = 0;
    printf("Enter Grade: ");
    scanf("%s", g);
    for (int i = 0; i < count; i++) {
        if (strcmp(s[i].grade, g) == 0) {
            printf("%s %d %.2f\n", s[i].name, s[i].roll, s[i].percentage);
            f = 1;
        }
    }
    if (!f) printf("No Students in this Grade\n");
}

void classAverage() {
    float avg = 0;
    for (int i = 0; i < count; i++) avg += s[i].percentage;
    avg /= count;
    printf("Class Average: %.2f\n", avg);
    printf("\nAbove Average:\n");
    for (int i = 0; i < count; i++)
        if (s[i].percentage > avg)
            printf("%s %.2f\n", s[i].name, s[i].percentage);
    printf("\nBelow Average:\n");
    for (int i = 0; i < count; i++)
        if (s[i].percentage < avg)
            printf("%s %.2f\n", s[i].name, s[i].percentage);
}

int main() {
    int ch;
    do {
        printf("\n1.Add Student\n2.Display All\n3.Search Roll\n4.Search Name\n5.Search Grade\n6.Class Average\n7.Exit\nEnter Choice: ");
        scanf("%d", &ch);
        if (ch == 1) add();
        else if (ch == 2) display();
        else if (ch == 3) searchRoll();
        else if (ch == 4) searchName();
        else if (ch == 5) findByGrade();
        else if (ch == 6) classAverage();
    } while (ch != 7);
    return 0;
}

