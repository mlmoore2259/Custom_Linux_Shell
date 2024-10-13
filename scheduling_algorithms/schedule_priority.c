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
        printf("Algorithm Description: This is the priority scheduling algorithm. The process with the highest priority gets executed first. \n");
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
 * Implement Priority scheduling algorithm here
 */
void schedule(){
	// Prints the current processes in the list 
        printf("\n");
	traverse(head);
        printf("\n");

	// Goes through the list finding the highest priority job and executing
	// them in order from highest to lowest priority. The frees memory after completion.
        struct node *temp;
        while(head != NULL){
                temp = findHighestPriority(head);
                run(temp->task, temp->task->burst);
		printf("%s runs to completion\n", temp->task->name);
                delete(&head, temp->task);
                free(temp->task->name);
                free(temp->task);
                free(temp);
        }
}


// Goes through the list and finds the process with the highest priority and 
// returns a pointer to it. Takes in the head of the list. 
struct node *findHighestPriority(struct node *head){
        struct node *temp = head;
        struct node *highest = head;
	// Compares current priority to the the last highest
        while(temp != NULL){
                if(temp->task->priority > highest->task->priority){
                        highest = temp;
                }
                temp = temp->next;
        }
        return highest;
}
