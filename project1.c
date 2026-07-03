// Project 1: Dynamic Student Record Engine
// Student ID: ALU006666
// Custom analysis: Performance Classification (A, B, C, D, F)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int id;
  char name[50];
  float grade;
} Student;

typedef void (*Operation)(Student *s, int n);

// letter grade for a score
char get_class(float grade) {
  if (grade >= 70) return 'A';
  if (grade >= 60) return 'B';
  if (grade >= 50) return 'C';
  if (grade >= 45) return 'D';
  return 'F';
}

void display_students(Student *s, int n) {
  if (n == 0) {
    printf("No students yet.\n");
    return;
  }
  printf("\n%s %s %s\n", "ID", "Name", "Grade");
  printf("\n");
  // pointer traversal instead of indexing
  for (Student *p = s; p < s + n; p++) {
    printf("%d %s %.1f\n", p->id, p->name, p->grade);
  }
}

void sort_students(Student *s, int n) {
  int mode;
  printf("Sort by 1) grade or 2) name: ");
  scanf("%d", &mode);

  // simple bubble sort
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - 1 - i; j++) {
      int swap;
      if (mode == 2)
	swap = strcmp(s[j].name, s[j + 1].name) > 0; // string comparison
      else
	swap = s[j].grade < s[j + 1].grade; // highest first

      if (swap) {
	Student tmp = s[j];
	s[j] = s[j + 1];
	s[j + 1] = tmp;
      }
    }
  }
  printf("Sorted.\n");
  display_students(s, n);
}

void calculate_average(Student *s, int n) {
  if (n == 0) {
    printf("No students yet.\n");
    return;
  }
  float sum = 0;
  for (Student *p = s; p < s + n; p++)
    sum += p->grade;
  printf("Average grade = %.2f\n", sum / n);
}

void find_top_student(Student *s, int n) {
  if (n == 0) {
    printf("No students yet.\n");
    return;
  }
  Student *top = s;
  for (Student *p = s + 1; p < s + n; p++) {
    if (p->grade > top->grade)
      top = p;
  }
  printf("Top student: %s (ID %d) with %.1f\n", top->name, top->id, top->grade);
}

// custom analysis: classify every student and count each grade
void performance_classification(Student *s, int n) {
  if (n == 0) {
    printf("No students yet.\n");
    return;
  }
  int countA = 0, countB = 0, countC = 0, countD = 0, countF = 0;

  printf("\nPerformance Classification\n");
  printf("\n");
  for (Student *p = s; p < s + n; p++) {
    char c = get_class(p->grade);
    printf("%s %.1f -> %c\n", p->name, p->grade, c);

    if (c == 'A') countA++;
    else if (c == 'B') countB++;
    else if (c == 'C') countC++;
    else if (c == 'D') countD++;
    else countF++;
  }
  printf("\nA: %d  B: %d  C: %d  D: %d  F: %d\n",
	 countA, countB, countC, countD, countF);
}

int main(void) {
  int capacity = 10;
  int count = 0;

  // allocate memory dynamically for the students
  Student *students = malloc(capacity * sizeof(Student));
  if (students == NULL) {
    printf("malloc failed\n");
    return 1;
  }

  // my dataset (10 students)
  Student data[] = {
    {1001, "Habeeb Dindi",    78.5},
    {1002, "Rowan Hongo",     97.4},
    {1003, "Paul M.",     54.8},
    {1004, "Paul 2 M.",     72.0},
    {1005, "Neville Iregi", 48.3},
    {1006, "Nkem Nweke",      88.9},
    {1007, "Monica",     61.7},
    {1008, "Modupe",      39.5},
    {1009, "Innocent",       75.6},
    {1010, "Pascal Louis",      58.2},
  };
  for (int i = 0; i < 10; i++)
    students[count++] = data[i];

  // table of function pointers for the menu
  Operation ops[5] = {
    display_students,
    sort_students,
    calculate_average,
    find_top_student,
    performance_classification
  };

  printf("\nStudent ID: ALU006666\n");
  printf("Analysis Function: Performance Classification\n\n");

  int choice;
  while (1) {
    printf("\n1. Add students\n");
    printf("2. Display students\n");
    printf("3. Sort students\n");
    printf("4. Calculate average grade\n");
    printf("5. Find top student\n");
    printf("6. Run custom analysis\n");
    printf("7. Exit\n");
    printf("Choice: ");

    if (scanf("%d", &choice) != 1)
      break;

    if (choice == 7)
      break;

    if (choice == 1) {
      // adding changes the array size so it's handled here
      int n;
      printf("How many students? ");
      scanf("%d", &n);

      for (int i = 0; i < n; i++) {
	// grow the array if it's full
	if (count == capacity) {
	  capacity = capacity * 2;
	  students = realloc(students, capacity * sizeof(Student));
	  if (students == NULL) {
	    printf("realloc failed\n");
	    return 1;
	  }
	}
	printf("ID: ");
	scanf("%d", &students[count].id);
	printf("Name: ");
	scanf(" %49[^\n]", students[count].name);
	printf("Grade: ");
	scanf("%f", &students[count].grade);
	count++;
      }
    } else if (choice >= 2 && choice <= 6) {
      // call the operation through the function pointer table
      ops[choice - 2](students, count);
    } else {
      printf("Invalid choice.\n");
    }
  }

  free(students);
  printf("Bye.\n");
  return 0;
}
