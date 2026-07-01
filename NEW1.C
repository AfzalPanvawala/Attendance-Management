#include <stdio.h>

#include <conio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LENGTH 50
#define MAX_ATTENDANCE 1000   // number of attendance records

struct Student {
    int id;
    char name[NAME_LENGTH];
    char division[10];
};

struct Attendance {
    int id;             // Roll number
    char date[15];      // dd-mm-yyyy
    int present;        // 1 = present, 0 = absent
};

struct Student students[MAX_STUDENTS];
struct Attendance attendances[MAX_ATTENDANCE];
int studentCount = 0;
int attendanceCount = 0;

/* ---------- File Handling ---------- */

void loadStudents() {
    FILE *fp;

    studentCount = 0;
    fp = fopen("students.txt", "r");
    if (fp != NULL) {
	while (fscanf(fp, "%d %s %s",
		      &students[studentCount].id,
		      students[studentCount].name,
		      students[studentCount].division) == 3) {
	    studentCount++;
	}
	fclose(fp);
    }

    attendanceCount = 0;
    fp = fopen("attendance.txt", "r");
   /* fp = fopen("students.txt", "r");  */
    if (fp != NULL) {
	while (fscanf(fp, "%d %s %d",
		      &attendances[attendanceCount].id,
		      attendances[attendanceCount].date,
		      &attendances[attendanceCount].present) == 3) {
	    attendanceCount++;
	}
	fclose(fp);
    }
}

void saveStudents() {
    FILE *fp;
    int i;

    fp = fopen("students.txt", "w");
    if (fp == NULL) {
	printf("Error saving students.txt!\n");
	return;
    }
    for (i = 0; i < studentCount; i++) {
	fprintf(fp, "%d %s %s\n",
		students[i].id,
		students[i].name,
		students[i].division);
    }
    fclose(fp);

	fp = fopen("attendance.txt", "w");
     /*	fp = fopen("students.txt", "w");*/
    if (fp == NULL) {
	printf("Error saving attendance.txt!\n");
	return;
    }
    for (i = 0; i < attendanceCount; i++) {
	fprintf(fp, "%d %s %d\n",
		attendances[i].id,
		attendances[i].date,
		attendances[i].present);
    }
    fclose(fp);
}

/* ---------- Core Functions ---------- */

void addStudent() {
    int n, i;
    printf("\nEnter how many students to add: ");
    scanf("%d", &n);

    for (i = 0; i < n && studentCount < MAX_STUDENTS; i++) {
	printf("Enter Roll No: ");
	scanf("%d", &students[studentCount].id);
	printf("Enter Name: ");
	scanf("%s", students[studentCount].name);
	printf("Enter Division: ");
	scanf("%s", students[studentCount].division);

	studentCount++;
	printf("Student added successfully.\n");
    }
    saveStudents();
}

void markAttendance() {
    char date[15];
    int i;

    if (studentCount == 0) {
	printf("No students found. Add students first.\n");
	return;
    }

    printf("Enter Date (dd-mm-yyyy): ");
    scanf("%s", date);

    printf("\n--- Mark Attendance for %s ---\n", date);
    for (i = 0; i < studentCount; i++) {
	char ch;
	printf("Is %s (Roll: %d, Div: %s) present? (P/A): ",
	       students[i].name, students[i].id, students[i].division);
	scanf(" %c", &ch);   // space before %c to clear buffer

	attendances[attendanceCount].id = students[i].id;
	strcpy(attendances[attendanceCount].date, date);
	attendances[attendanceCount].present =
	    (ch == 'P' || ch == 'p') ? 1 : 0;
	attendanceCount++;
    }
    saveStudents();
}

void displayAttendance() {
    int i,total=0;
    if (attendanceCount == 0) {
	printf("No attendance records available.\n");
	return;
    }

    printf("\nRoll\tDate\t     Divison\tStatus\tTotal\n");
    printf("----------------------------------------------\n");
    for (i = 0; i < attendanceCount; i++) {
	printf("%d\t%s\t%s\t%s\t  %d\n",
	       attendances[i].id,
	       attendances[i].date,
	       students[i].division,
	       attendances[i].present ? "Present" : "Absent",total);
	       total += attendances[i].present;
    }
    /* printf("Total Present: %d\n", total);*/
}

void searchStudent() {
    int key_id, i;
    if (studentCount == 0) {
	printf("No students found.\n");
	return;
    }

    printf("\nEnter Roll No to search: ");
    scanf("%d", &key_id);

    printf("\nAttendance record for Roll No: %d\n", key_id);
    printf("Date\t\tName\tStatus\n");
    printf("------------------------\n");
    for (i = 0; i < attendanceCount; i++) {
	if (attendances[i].id == key_id) {
	    printf("%s\t%s\t%s\n",
		   attendances[i].date,
		   students[i].name,
		   attendances[i].present ? "Present" : "Absent");
	  /*  total += attendances[i].present;*/
	}
    }
   /* printf("Total Present: %d\n", total);*/
}

/* ---------- Main Menu ---------- */

void main() {
    int choice;
    clrscr();
    loadStudents();

    do {
	printf("\n\t++++++++++++++++++++++++++++++\n");
	printf("\t+ Attendance Management System +\n");
	printf("\t++++++++++++++++++++++++++++++\n");
	printf("\t1. Add Student\n");
	printf("\t2. Mark Attendance (Date-wise)\n");
	printf("\t3. Display All Attendance\n");
	printf("\t4. Search Student by Roll No\n");
	printf("\t0. Exit\n");
	printf("\tEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: markAttendance(); break;
            case 3: displayAttendance(); break;
            case 4: searchStudent(); break;
            case 0: exit(0); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    getch();
}
