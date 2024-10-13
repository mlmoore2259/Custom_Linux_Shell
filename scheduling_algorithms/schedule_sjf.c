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
struct node *head; //start of linked list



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
        printf("Algorithm Description: This is the Shortest Job First scheduling algorithm. It finds the task with the shortest burst time and executes that first regardless of priority. \n");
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
 * Implement SJF scheduling algorithm here
 */
void schedule(){
	// Prints all processes in the linked list
	printf("\n");
	traverse(head);
	printf("\n");

	// Goes through the linked list finding the shortest job and executing
	// them from shortest to longest. Then frreing memory after completion.
	struct node *temp;
	while(head != NULL){
		temp = findShortestJob(head);
		printf("%s runs to completion\n", temp->task->name);
		run(temp->task, temp->task->burst);
		delete(&head, temp->task);
		free(temp->task->name);
		free(temp->task);
		free(temp);
	}
}


// Goes through the linked list looking for the process that takes the least time
// then returns a pointer to that process
struct node *findShortestJob(struct node *head){
	struct node *temp = head;
	struct node *shortest = head;
	// Compares the current node priority to the current shortest
	while(temp != NULL){
		if(temp->task->burst < shortest->task->burst){
			shortest = temp;
		}
		temp = temp->next;
	}
	return shortest;
}
