#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 30
#define SUBJECTS 5

struct Student {
    int ID;
    char name[50];
    int marks[SUBJECTS];
    int total;
    float percentage;
    char grade;
    char status[10];
};

int main() {

    struct Student students[MAX_STUDENTS];
    int num_students = 0;
    bool data_exists = false;
    int choice;

    // Subject names
    char *s[SUBJECTS] = {
        "Physics",
        "Maths",
        "C Programming",
        "English",
        "Problem Solving"
    };

    printf("==================================================\n");
    printf("        STUDENTS RESULT AND GRADE ANALYSER        \n");
    printf("==================================================\n");

    do {

        printf("\n--- MAIN MENU ---\n");
        printf("1. Enter Student Details & Marks\n");
        printf("2. Display All Student Results\n");
        printf("3. Display Class Topper\n");
        printf("4. Display Class Average Percentage\n");
        printf("5. Search Student Details\n");
        printf("6. Delete Particular Student Details\n");
        printf("7. Exit\n");

        printf("Enter your choice (1-7): ");
        scanf("%d", &choice);

        // CHOICE 1: ENTER STUDENT DETAILS
        if (choice == 1) {

            if (num_students < MAX_STUDENTS) {

                int i = num_students;
                int valid;

                printf("\n--- Entering Details for Student %d ---\n", i + 1);

                students[i].ID = i + 1;

                printf("Student ID: %d\n", students[i].ID);

                // Student name validation
                do {

                    valid = 1;

                    printf("Enter student name: ");
                    scanf("%49s", students[i].name);

                    for (int j = 0; students[i].name[j] != '\0'; j++) {

                        if (!isalpha((unsigned char)students[i].name[j])) {
                            valid = 0;
                            break;
                        }
                    }

                    if (valid == 0) {
                        printf("Invalid name! Enter letters only.\n");
                    }

                } while (valid == 0);

                int total = 0;
                bool passed = true;

                // INPUT MARKS FOR FIVE SUBJECTS
                for (int sub = 0; sub < SUBJECTS; sub++) {

                    int m;
                    int ch;

                    printf("Enter marks for %s (0-100): ", s[sub]);

                    while (1) {

                        if (scanf("%d", &m) == 1 && m >= 0 && m <= 100) {
                            break;
                        }

                        printf("Invalid marks! Enter again (0-100): ");

                        while ((ch = getchar()) != '\n' && ch != EOF);
                    }

                    students[i].marks[sub] = m;
                    total += m;

                    if (m < 35) {
                        passed = false;
                    }
                }

                // Calculate total and percentage
                students[i].total = total;
                students[i].percentage = total / 5.0;

                // Calculate grade and status
                if (!passed) {

                    students[i].grade = 'F';
                    strcpy(students[i].status, "FAIL");

                } else {

                    strcpy(students[i].status, "PASS");

                    if (students[i].percentage >= 90) {
                        students[i].grade = 'O';
                    }
                    else if (students[i].percentage >= 80) {
                        students[i].grade = 'A';
                    }
                    else if (students[i].percentage >= 70) {
                        students[i].grade = 'B';
                    }
                    else if (students[i].percentage >= 60) {
                        students[i].grade = 'C';
                    }
                    else {
                        students[i].grade = 'D';
                    }
                }

                num_students++;
                data_exists = true;

                printf("\nAll student records saved successfully!\n");
                printf("Total no of students stored: %d\n", num_students);

            } else {

                printf("\nMaximum limit of 30 students is reached!\n");
            }
        }

        // CHOICE 2: DISPLAY ALL STUDENT RESULTS
        else if (choice == 2) {

            if (data_exists) {

                printf("\n====================================================================\n");

                printf("%-10s %-20s %-10s %-12s %-14s %-8s\n",
                       "Student ID", "Student Name", "Total",
                       "Percentage", "Grade", "Status");

                printf("====================================================================\n");

                for (int i = 0; i < num_students; i++) {

                    printf("%-10d %-20s %-10d %-13.2f%% %-8c %-8s\n",
                           students[i].ID,
                           students[i].name,
                           students[i].total,
                           students[i].percentage,
                           students[i].grade,
                           students[i].status);
                }

                printf("====================================================================\n");

            } else {

                printf("\nEnter student details first!\n");
            }
        }

        // CHOICE 3: DISPLAY CLASS TOPPER
        else if (choice == 3) {

            if (data_exists) {

                int topper_idx = 0;

                for (int i = 1; i < num_students; i++) {

                    if (students[i].total > students[topper_idx].total) {
                        topper_idx = i;
                    }
                }

                printf("\n--- CLASS TOPPER ---\n");
                printf("ID         : %d\n", students[topper_idx].ID);
                printf("Name       : %s\n", students[topper_idx].name);
                printf("Total Marks: %d / 500\n", students[topper_idx].total);
                printf("Percentage : %.2f%%\n", students[topper_idx].percentage);
                printf("Grade      : %c\n", students[topper_idx].grade);
                printf("Status     : %s\n", students[topper_idx].status);

            } else {

                printf("\nEnter student details first!\n");
            }
        }

        // CHOICE 4: CLASS AVERAGE
        else if (choice == 4) {

            if (data_exists) {

                float total_class_percentage = 0.0;

                for (int i = 0; i < num_students; i++) {
                    total_class_percentage += students[i].percentage;
                }

                printf("\n--- CLASS ANALYTICS ---\n");
                printf("Total Students Analysed: %d\n", num_students);

                printf("Class Average Percentage: %.2f%%\n",
                       total_class_percentage / num_students);

            } else {

                printf("\nEnter student details first!\n");
            }
        }

        // CHOICE 5: SEARCH STUDENT
        else if (choice == 5) {

            if (data_exists) {

                int Search_ID;
                bool found = false;

                printf("Enter the student ID: ");
                scanf("%d", &Search_ID);

                for (int i = 0; i < num_students; i++) {

                    if (students[i].ID == Search_ID) {

                        found = true;

                        printf("\nStudent details found!\n");
                        printf("Student ID : %d\n", students[i].ID);
                        printf("Name       : %s\n", students[i].name);
                        printf("Total      : %d / 500\n", students[i].total);
                        printf("Percentage : %.2f%%\n", students[i].percentage);
                        printf("Grade      : %c\n", students[i].grade);
                        printf("Status     : %s\n", students[i].status);

                        break;
                    }
                }

                if (!found) {
                    printf("\nRECORD NOT FOUND!\n");
                }

            } else {

                printf("\nEnter student details first!\n");
            }
        }

        // CHOICE 6: DELETE STUDENT
        else if (choice == 6) {

            if (data_exists) {

                int id, i;

                printf("Enter the specific ID to delete: ");
                scanf("%d", &id);

                for (i = 0; i < num_students; i++) {

                    if (id == students[i].ID) {
                        printf("Student ID is found!\n");
                        break;
                    }
                }

                if (i < num_students) {

                    for (int j = i; j < num_students - 1; j++) {
                        students[j] = students[j + 1];
                    }

                    num_students--;

                    if (num_students == 0) {
                        data_exists = false;
                    }

                    printf("Student deleted successfully!\n");

                } else {

                    printf("ID is not found!\n");
                }

            } else {

                printf("\nNo student records available to delete!\n");
            }
        }

        // CHOICE 7: EXIT
        else if (choice == 7) {

            printf("\nExiting Students Result and Grade Analyser. Goodbye!\n");
        }

        else {

            printf("\nInvalid Choice! Select between 1 and 7.\n");
        }

    } while (choice != 7);

    return 0;
}