#include <stdio.h>
#include <string.h>

#define MAX 50
#define LEN 100

typedef struct {
    char title[LEN];
    int done;
} Task;

void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    Task tasks[MAX];
    int count = 0;
    int choice, num;

    while (1) {
        printf("\n--- TO-DO LIST ---\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Mark Completed\n");
        printf("4. Delete Task\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("Invalid input.\n");
            continue;
        }
        clearInput();

        if (choice == 1) {
            if (count >= MAX) {
                printf("List is full.\n");
                continue;
            }
            printf("Enter task: ");
            if (fgets(tasks[count].title, LEN, stdin) != NULL) {
                tasks[count].title[strcspn(tasks[count].title, "\n")] = '\0';
                tasks[count].done = 0;
                count++;
                printf("Task added.\n");
            }
        } else if (choice == 2) {
            if (count == 0) {
                printf("No tasks found.\n");
            } else {
                for (int i = 0; i < count; i++) {
                    printf("%d. [%s] %s\n",
                           i + 1,
                           tasks[i].done ? "Done" : "Pending",
                           tasks[i].title);
                }
            }
        } else if (choice == 3) {
            printf("Enter task number to mark completed: ");
            if (scanf("%d", &num) == 1 && num >= 1 && num <= count) {
                tasks[num - 1].done = 1;
                printf("Task marked as completed.\n");
            } else {
                printf("Invalid task number.\n");
            }
            clearInput();
        } else if (choice == 4) {
            printf("Enter task number to delete: ");
            if (scanf("%d", &num) == 1 && num >= 1 && num <= count) {
                for (int i = num - 1; i < count - 1; i++) {
                    tasks[i] = tasks[i + 1];
                }
                count--;
                printf("Task deleted.\n");
            } else {
                printf("Invalid task number.\n");
            }
            clearInput();
        } else if (choice == 5) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}
