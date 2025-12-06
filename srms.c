#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    int marks;
};

// ---------- LOGIN FUNCTION ----------
int login(char *role) {
    char username[50], password[50];
    char fuser[50], fpass[50], frole[50];

    printf("\n=== LOGIN ===\n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    FILE *fp = fopen("credentials.txt", "r");
    if (!fp) {
        printf("Error: credentials.txt not found!\n");
        return 0;
    }

    while (fscanf(fp, "%s %s %s", fuser, fpass, frole) != EOF) {
        if (strcmp(username, fuser) == 0 && strcmp(password, fpass) == 0) {
            strcpy(role, frole);
            fclose(fp);
            printf("Login successful! Role: %s\n\n", role);
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid credentials!\n");
    return 0;
}

// ---------- ADD STUDENT ----------
void addStudent() {
    struct Student s;
    FILE *fp = fopen("students.txt", "a");

    printf("\nEnter Roll No: ");
    scanf("%d", &s.roll);
    printf("Enter Name: ");
    scanf("%s", s.name);
    printf("Enter Marks: ");
    scanf("%d", &s.marks);

    fprintf(fp, "%d %s %d\n", s.roll, s.name, s.marks);
    fclose(fp);

    printf("Student added successfully!\n");
}

// ---------- SEARCH STUDENT ----------
void searchStudent() {
    int r;
    struct Student s;
    int found = 0;

    printf("\nEnter Roll No to search: ");
    scanf("%d", &r);

    FILE *fp = fopen("students.txt", "r");
    while (fscanf(fp, "%d %s %d", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll == r) {
            printf("\nRecord Found:\nRoll: %d\nName: %s\nMarks: %d\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found) printf("Record not found!\n");
}

// ---------- DELETE STUDENT ----------
void deleteStudent() {
    int r, found = 0;
    struct Student s;

    printf("\nEnter Roll No to delete: ");
    scanf("%d", &r);

    FILE *fp = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    while (fscanf(fp, "%d %s %d", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll != r) {
            fprintf(temp, "%d %s %d\n", s.roll, s.name, s.marks);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found) printf("Record deleted!\n");
    else printf("Record not found!\n");
}

// ---------- UPDATE STUDENT ----------
void updateStudent() {
    int r, found = 0;
    struct Student s;

    printf("\nEnter Roll No to update: ");
    scanf("%d", &r);

    FILE *fp = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    while (fscanf(fp, "%d %s %d", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll == r) {
            printf("Enter new Name: ");
            scanf("%s", s.name);
            printf("Enter new Marks: ");
            scanf("%d", &s.marks);
            found = 1;
        }
        fprintf(temp, "%d %s %d\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found) printf("Record updated!\n");
    else printf("Record not found!\n");
}

// ---------- MENU ----------
int main() {
    char role[20];
    int choice;

    if (!login(role)) return 0;

    while (1) {
        printf("\n====== STUDENT RECORD SYSTEM ======\n");
        printf("1. Add Student (admin/staff only)\n");
        printf("2. Search Student\n");
        printf("3. Update Student (admin/staff only)\n");
        printf("4. Delete Student (admin only)\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (strcmp(role, "guest") == 0 || strcmp(role, "user") == 0) {
                printf("Access Denied!\n");
            } else addStudent();
        }
        else if (choice == 2) searchStudent();
        else if (choice == 3) {
            if (strcmp(role, "guest") == 0 || strcmp(role, "user") == 0) {
                printf("Access Denied!\n");
            } else updateStudent();
        }
        else if (choice == 4) {
            if (strcmp(role, "admin") != 0) {
                printf("Only admin can delete!\n");
            } else deleteStudent();
        }
        else if (choice == 5) break;
        else printf("Invalid choice!\n");
    }

    return 0;
}
