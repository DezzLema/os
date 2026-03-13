#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include "schedulers.h"
#include "task.h"
#include "cpu.h"

struct node *taskList = NULL;

void add(char *name, int priority, int burst) {
    Task *newTask = malloc(sizeof(Task));
    if (newTask == NULL) {
        perror("Failed to allocate memory for new task");
        exit(EXIT_FAILURE);
    }
    newTask->name = strdup(name);
    if (newTask->name == NULL) {
        perror("Failed to allocate memory for task name");
        free(newTask);
        exit(EXIT_FAILURE);
    }
    newTask->priority = priority;
    newTask->burst = burst;

    insert(&taskList, newTask);
}

void schedule() {
    // Сначала сортируем по приоритету
    struct node *i, *j;
    for (i = taskList; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->task->priority < j->task->priority) {
                Task *temp = i->task;
                i->task = j->task;
                j->task = temp;
            }
        }
    }
    
    // Группируем задачи по приоритету и применяем RR
    int current_priority = -1;
    struct node *group_start = NULL;
    
    while (taskList != NULL) {
        // Находим первую задачу с наивысшим приоритетом
        struct node *current = taskList;
        int highest_priority = -1;
        
        while (current != NULL) {
            if (current->task->priority > highest_priority) {
                highest_priority = current->task->priority;
            }
            current = current->next;
        }
        
        // Выполняем все задачи с этим приоритетом по RR
        int tasks_remaining = 1;
        while (tasks_remaining > 0) {
            tasks_remaining = 0;
            current = taskList;
            
            while (current != NULL) {
                if (current->task->priority == highest_priority) {
                    tasks_remaining++;
                    
                    Task *task = current->task;
                    int timeSlice = (task->burst > QUANTUM) ? QUANTUM : task->burst;
                    run(task, timeSlice);
                    task->burst -= timeSlice;
                    
                    if (task->burst <= 0) {
                        struct node *to_delete = current;
                        current = current->next;
                        delete(&taskList, to_delete->task);
                        tasks_remaining--;
                    } else {
                        current = current->next;
                    }
                } else {
                    current = current->next;
                }
            }
        }
    }
}
