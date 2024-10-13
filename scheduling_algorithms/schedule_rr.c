#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "schedulers.h"
#include "task.h"
#include "list.h"
#include "cpu.h"
#include <stdbool.h>

bool FirstPrint = false;

//Create your nodes here
struct node *head; // Start of linked list



/**
 * Adds tasks struct to the linked list of tasks
 * @param name The name of the task
 * @param priority The priority of the task
 * @param burst The CPU burst time of the task
 */
void add(char *name, int priority, int burst){
    if (FirstPrint == false)
    {
        FirstPrint = true;
        printf("-------------------------------------------------------------\n");
        printf("Algorithm Description: This is the Round Robin scheduling algorithm. It starts at the beginning of the process list and execute the current process for a predetermined time quantum. Once that time quantum is up it will move onto the next process. \n");
        printf("-------------------------------------------------------------\n\n");
    }
    
    //dynamically allocate task and then call insert function 
	Task *task = malloc(sizeof(task));
	task->name = name;
	task->priority = priority;
	task->burst = burst;
	insert(&head, task);
	printf("Inserting task %s into linked list\n", task->name);
}

/**
 * Invokes the scheduler to run the task
 * Implement RR scheduling algorithm here
 */
void schedule(){
	// Prints the current processes in the list
	printf("\n");
	traverse(head);
        printf("\n");

	struct node *temp;
	struct node *nextNode;
	// resets at the head of the list
	while(head != NULL){
		temp = head;
		// Goes through each process and executes for the time quantum
		while(temp != NULL){
			// Case where the process requires more than quantum
			if(temp->task->burst > QUANTUM){
				run(temp->task, QUANTUM);
				temp->task->burst = temp->task->burst - QUANTUM;
				temp = temp->next;
			}
			// Case where process requires <= time quantum
			else{
				run(temp->task, temp->task->burst);
				printf("%s runs to completion\n", temp->task->name);
				nextNode = temp->next;
                		delete(&head, temp->task);
				// Free memory
                		free(temp->task->name);
                		free(temp->task);
                		free(temp);
                		temp = nextNode;
			}
		}
	}
}
