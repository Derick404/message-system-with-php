#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50
#define FILE_NAME "students.dat"

typedef struct {
    int id;
    char name[NAME_LEN];
    float gpa;
} Student;

/* Function prototypes */
void addStudent(Student **students, int *count);
void saveToFile(Student *students, int count);
void loadFromFile(Student **students, int *count);
void printStudents(const Student *students, int count);
int compareByGPA(const void *a, const void *b);
int compareByName(const void *a, const void *b);

int main(void) {
    Student *students = NULL;
    int count = 0;
    int choice;

    loadFromFile(&students, &count);

    do {
        printf("\n--- Student Manager ---\n");
        printf("1. Add student\n");
        printf("2. List students\n");
        printf("3. Sort by GPA\n");
        printf("4. Sort by name\n");
        printf("5. Save & exit\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid input\n");
            break;
        }

        switch (choice) {
            case 1:
                addStudent(&students, &count);
                break;
            case 2:
                printStudents(students, count);
                break;
            case 3:
                qsort(students, count, sizeof(Student), compareByGPA);
                printf("Sorted by GPA.\n");
                break;
            case 4:
                qsort(students, count, sizeof(Student), compareByName);
                printf("Sorted by name.\n");
                break;
            case 5:
                saveToFile(students, count);
                printf("Data saved. Exiting...\n");
                break;
            default:
                printf("Unknown option\n");
        }
    } while (choice != 5);

    free(students);
    return 0;
}

/* Adds a new student using dynamic memory */
void addStudent(Student **students, int *count) {
    Student *temp = realloc(*students, (*count + 1) * sizeof(Student));
    if (!temp) {
        perror("Memory allocation failed");
        return;
    }

    *students = temp;
    Student *s = &(*students)[*count];

    printf("ID: ");
    scanf("%d", &s->id);

    printf("Name: ");
    scanf(" %49[^\n]", s->name);

    printf("GPA: ");
    scanf("%f", &s->gpa);

    (*count)++;
}

/* Save records to binary file */
void saveToFile(Student *students, int count) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (!fp) {
        perror("File open failed");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(students, sizeof(Student), count, fp);

    fclose(fp);
}

/* Load records from binary file */
void loadFromFile(Student **students, int *count) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) return;

    fread(count, sizeof(int), 1, fp);

    *students = malloc((*count) * sizeof(Student));
    if (!*students) {
        perror("Memory allocation failed");
        fclose(fp);
        return;
    }

    fread(*students, sizeof(Student), *count, fp);
    fclose(fp);
}

/* Print all students */
void printStudents(const Student *students, int count) {
    if (count == 0) {
        printf("No students available.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | GPA: %.2f\n",
               students[i].id,
               students[i].name,
               students[i].gpa);
    }
}

/* Comparison functions for qsort */
int compareByGPA(const void *a, const void *b) {
    float gpaA = ((Student *)a)->gpa;
    float gpaB = ((Student *)b)->gpa;
    return (gpaA < gpaB) - (gpaA > gpaB);
}

int compareByName(const void *a, const void *b) {
    return strcmp(((Student *)a)->name,
                  ((Student *)b)->name);
}
