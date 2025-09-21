#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct person {
    int id;
    char* name;
    int age;
    int height;
    int weight;
} person;
person* read_data(int* n) {
    FILE* fp = fopen("student_data.txt", "r");
    if (!fp) {
        printf("Error: Unable to open file.\n");
        return NULL;
    }
    fscanf(fp, "%d", n);
    person* persons = (person*)malloc((*n) * sizeof(person));
    for (int i = 0; i < *n; i++) {
        fscanf(fp, "%d %s %d %d %d", &persons[i].id, persons[i].name, &persons[i].age, &persons[i].height, &persons[i].weight);
    }
    fclose(fp);
    return persons;
}
void swap(person* arr, int i, int j) {
    person temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}
void create_min_heap(person* arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        int parent = i;
        int left_child = 2 * i + 1;
        int right_child = 2 * i + 2;
        while (left_child < n) {
            int min_child = left_child;
            if (right_child < n && arr[right_child].age < arr[left_child].age) {
                min_child = right_child;
            }
            if (arr[min_child].age < arr[parent].age) {
                swap(arr, parent, min_child);
                parent = min_child;
                left_child = 2 * parent + 1;
                right_child = 2 * parent + 2;
            } else {
                break;
            }
        }
    }
}
void create_max_heap(person* arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        int parent = i;
        int left_child = 2 * i + 1;
        int right_child = 2 * i + 2;
        while (left_child < n) {
            int max_child = left_child;
            if (right_child < n && arr[right_child].weight > arr[left_child].weight) {
                max_child = right_child;
            }
            if (arr[max_child].weight > arr[parent].weight) {
                swap(arr, parent, max_child);
                parent = max_child;
                left_child = 2 * parent + 1;
                right_child = 2 * parent + 2;
            } else {
                break;
            }
        }
    }
}

void insert_min_heap(person* arr, int* n, person new_person) {
    
    (*n)++;
    arr = (person*)realloc(arr, (*n) * sizeof(person));

    arr[*n - 1] = new_person;
    create_min_heap(arr, *n);
}
void delete_min_heap(person* arr, int* n) {
    if (*n == 0) {
        printf("Error: Heap is empty.\n");
        return;
    }
    printf("Deleted person: %s (age: %d)\n", arr[0].name, arr[0].age);
    (*n)--;
    arr[0] = arr[*n];
    create_min_heap(arr, *n);
    arr = (person*)realloc(arr, (*n) * sizeof(person));
}
int main() {
    int n;
    person* persons = read_data(&n);

    if (!persons) {
        return 1;
    }

    int choice;
    while (1) {
        printf("\nMAIN MENU (HEAP)\n");
        printf("1. Read Data\n");
        printf("2. Create a Min-heap based on the age\n");
        printf("3. Create a Max-heap based on the weight\n");
        printf("4. Display weight of the youngest person\n");
        printf("5. Insert a new person into the Min-heap\n");
        printf("6. Delete the oldest person\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                persons = read_data(&n);
                break;
            case 2:
                create_min_heap(persons, n);
                printf("Min-heap created based on age.\n");
                break;
            case 3:
                create_max_heap(persons, n);
                printf("Max-heap created based on weight.\n");
                break;
            case 4:
                printf("Weight of the youngest person: %d\n", persons[n - 1].weight);
                break;
            case 5:
                person new_person;
                printf("Enter the new person's data:\n");
                printf("ID: ");
                scanf("%d", &new_person.id);
                printf("Name: ");
                scanf("%s", new_person.name);
                printf("Age: ");
                scanf("%d", &new_person.age);
                printf("Height: ");
                scanf("%d", &new_person.height);
                printf("Weight: ");
                scanf("%d", &new_person.weight);
                insert_min_heap(persons, &n, new_person);
                printf("New person inserted into the min-heap.\n");
                break;
            case 6:
                delete_min_heap(persons, &n);
                break;
            case 7:
                printf("Exiting the program.\n");
                free(persons);
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
}


