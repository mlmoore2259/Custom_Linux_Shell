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
        printf("Algorithm Description: This is the first come first served scheduling algorithm. It executes tasks based on when they arrive. Since all of these tasks arrived at the same time they can execute in any order. \n");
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
 * Implement FCFS scheduling algorithm here
 */
void schedule(){
	// Prints all of the processes in the list
	printf("\n");
	traverse(head);
	printf("\n");
	struct node *temp = head;
	struct node *nextNode;

	// Goes through the list in order and execute each process in full
	// and frees them from memory after completion
	while(temp != NULL){
		run(temp->task, temp->task->burst);
		printf("%s runs to completion\n", temp->task->name);
		nextNode = temp->next;
		delete(&head, temp->task);
		free(temp->task->name);
		free(temp->task);
		free(temp);
		temp = nextNode;
	}
}
