#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Task node
typedef struct Task {
    char name[100];
    int priority;
    struct Task* next;
} Task;

// Priority Queue
typedef struct {
    Task* head;
} PriorityQueue;

// Create new task
Task* createTask(char* name, int priority) {
    Task* newTask = (Task*)malloc(sizeof(Task));
    strcpy(newTask->name, name);
    newTask->priority = priority;
    newTask->next = NULL;
    return newTask;
}

// Initialize queue
void initQueue(PriorityQueue* pq) {
    pq->head = NULL;
}

// Add task in sorted order (lower number = higher priority)
void addTask(PriorityQueue* pq, char* name, int priority) {
    Task* newTask = createTask(name, priority);

    // If queue empty OR new task has higher priority
    if (pq->head == NULL || priority < pq->head->priority) {
        newTask->next = pq->head;
        pq->head = newTask;
    } else {
        Task* current = pq->head;
        while (current->next != NULL && current->next->priority <= priority) {
            current = current->next;
        }
        newTask->next = current->next;
        current->next = newTask;
    }
    printf("Task \"%s\" added with priority %d.\n", name, priority);
}

// Remove highest-priority task
void popTask(PriorityQueue* pq) {
    if (pq->head == NULL) {
        printf("No tasks available!\n");
        return;
    }
    Task* temp = pq->head;
    printf("Completed: %s (Priority %d)\n", temp->name, temp->priority);
    pq->head = pq->head->next;
    free(temp);
}

// View all tasks
void viewTasks(PriorityQueue* pq) {
    if (pq->head == NULL) {
        printf("No tasks in the queue.\n");
        return;
    }
    Task* current = pq->head;
    printf("\nTasks by Priority:\n");
    while (current != NULL) {
        printf("- %s (Priority: %d)\n", current->name, current->priority);
        current = current->next;
    }
}

// Menu-driven application
int main() {
    PriorityQueue scheduler;
    initQueue(&scheduler);

    int choice, priority;
    char name[100];

    while (1) {
        printf("\n--- Task Scheduler ---\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Complete Next Task\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter task name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0'; // remove newline
                printf("Enter priority (smaller = higher priority): ");
                scanf("%d", &priority);
                addTask(&scheduler, name, priority);
                break;
            case 2:
                viewTasks(&scheduler);
                break;
            case 3:
                popTask(&scheduler);
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}