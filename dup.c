#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define CREDENTIAL_FILE "credentials.txt"

struct Student {
    int roll;
    char name[50];
    float marks;
};

char currentUser[20];
char currentRole[10];

int loginSystem();
void mainMenu();
void adminMenu();
void userMenu();
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

/* helper to clear stdin leftover */
void clear_stdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int main() {
    if (loginSystem()) {
        mainMenu();
    } else {
        printf("\nLogin failed. Exiting...\n");
    }
    return 0;
}

int loginSystem() {
    char username[20], password[20];
    char fileUser[20], filePass[20], fileRole[10];

    printf("============ Login Screen ==============\n");
    printf("Username: ");
    fflush(stdout);
    if (scanf("%19s", username) != 1) { printf("Input error\n"); return 0; }
    printf("Password: ");
    fflush(stdout);
    if (scanf("%19s", password) != 1) { printf("Input error\n"); return 0; }
    clear_stdin();

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        printf("Error: %s not found! Create it with username password role (e.g. admin admin123 ADMIN)\n", CREDENTIAL_FILE);
        return 0;
    }

    while (fscanf(fp, "%19s %19s %9s", fileUser, filePass, fileRole) == 3) {
        if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
            strcpy(currentRole, fileRole);
            strcpy(currentUser, fileUser);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void mainMenu() {
    if (strcmp(currentRole, "ADMIN") == 0)
        adminMenu();
    else
        userMenu();
}

void adminMenu() {
    int choice;
    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add New Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        fflush(stdout);
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            clear_stdin();
            continue;
        }
        clear_stdin();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: return;
            default: printf("Invalid choice!\n");
        }
    } while (1);
}

void userMenu() {
    int choice;
    do {
        printf("\n===== USER MENU =====\n");
        printf("1. Display All Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        fflush(stdout);
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            clear_stdin();
            continue;
        }
        clear_stdin();

        switch (choice) {
            case 1: displayStudents(); break;
            case 2: searchStudent(); break;
            case 3: return;
            default: printf("Invalid choice!\n");
        }
    } while (1);
}

void addStudent() {
    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) {
        printf("Error opening %s for appending!\n", STUDENT_FILE);
        return;
    }

    struct Student st;

    printf("Enter Roll No: ");
    fflush(stdout);
    if (scanf("%d", &st.roll) != 1) { printf("Invalid roll\n"); clear_stdin(); fclose(fp); return; }
    clear_stdin();

    printf("Enter Name (no spaces): ");
    fflush(stdout);
    if (scanf("%49s", st.name) != 1) { printf("Invalid name\n"); clear_stdin(); fclose(fp); return; }
    clear_stdin();

    printf("Enter Marks: ");
    fflush(stdout);
    if (scanf("%f", &st.marks) != 1) { printf("Invalid marks\n"); clear_stdin(); fclose(fp); return; }
    clear_stdin();

    fprintf(fp, "%d %s %.2f\n", st.roll, st.name, st.marks);
    fclose(fp);

    printf("Student added successfully!\n");
}

void displayStudents() {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found! (%s not present)\n", STUDENT_FILE);
        return;
    }

    struct Student st;
    printf("\nROLL\tNAME\tMARKS\n");
    printf("---------------------------\n");

    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) == 3) {
        printf("%d\t%s\t%.2f\n", st.roll, st.name, st.marks);
    }

    fclose(fp);
}

void searchStudent() {
    int r, found = 0;
    struct Student st;

    printf("Enter roll number to search: ");
    fflush(stdout);
    if (scanf("%d", &r) != 1) { printf("Invalid input\n"); clear_stdin(); return; }
    clear_stdin();

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("File not found!\n");
        return;
    }

    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) == 3) {
        if (st.roll == r) {
            printf("\nRecord Found!\n");
            printf("Roll: %d\nName: %s\nMarks: %.2f\n", st.roll, st.name, st.marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("No record found!\n");

    fclose(fp);
}

void updateStudent() {
    int r, found = 0;
    struct Student st;

    printf("Enter roll number to update: ");
    fflush(stdout);
    if (scanf("%d", &r) != 1) { printf("Invalid input\n"); clear_stdin(); return; }
    clear_stdin();

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) { printf("Student file not found!\n"); return; }
    FILE *temp = fopen("temp.txt", "w");
    if (!temp) { printf("Unable to create temporary file!\n"); fclose(fp); return; }

    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) == 3) {
        if (st.roll == r) {
            found = 1;
            printf("Enter new Name (no spaces): ");
            fflush(stdout);
            if (scanf("%49s", st.name) != 1) { strcpy(st.name, ""); }
            clear_stdin();
            printf("Enter new Marks: ");
            fflush(stdout);
            if (scanf("%f", &st.marks) != 1) { st.marks = 0.0f; }
            clear_stdin();
        }
        fprintf(temp, "%d %s %.2f\n", st.roll, st.name, st.marks);
    }

    fclose(fp);
    fclose(temp);

    /* If rename/remove fail, notify user */
    if (remove(STUDENT_FILE) != 0) {
        printf("Warning: could not remove original file\n");
    }
    if (rename("temp.txt", STUDENT_FILE) != 0) {
        printf("Warning: could not rename temp file to %s\n", STUDENT_FILE);
    }

    if (found)
        printf("Record Updated!\n");
    else
        printf("Record Not Found!\n");
}

void deleteStudent() {
    int r, found = 0;
    struct Student st;

    printf("Enter roll number to delete: ");
    fflush(stdout);
    if (scanf("%d", &r) != 1) { printf("Invalid input\n"); clear_stdin(); return; }
    clear_stdin();

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) { printf("Student file not found!\n"); return; }
    FILE *temp = fopen("temp.txt", "w");
    if (!temp) { printf("Unable to create temporary file!\n"); fclose(fp); return; }

    while (fscanf(fp, "%d %49s %f", &st.roll, st.name, &st.marks) == 3) {
        if (st.roll != r) {
            fprintf(temp, "%d %s %.2f\n", st.roll, st.name, st.marks);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    if (remove(STUDENT_FILE) != 0) {
        printf("Warning: could not remove original file\n");
    }
    if (rename("temp.txt", STUDENT_FILE) != 0) {
        printf("Warning: could not rename temp file to %s\n", STUDENT_FILE);
    }

    if (found)
        printf("Record Deleted!\n");
    else
        printf("Record Not Found!\n");
}
