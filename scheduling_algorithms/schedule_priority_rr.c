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
struct node *head;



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
        printf("Algorithm Description: This is the Priority Round Robin scheduling algorithm. It will execute the entire process if it is the highest priority and the only one of that priority. When there are processes of the smae priority it will execute them in round robin. \n");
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
 * Implement Priority RR scheduling algorithm here
 */
void schedule(){
	printf("\n");
	traverse(head);
	printf("\n");
	struct node *temp;
    	struct node *nextNode;

	while(head != NULL){
        	temp = findHighestPriority(head);
        	// Check if there are other processes with the same priority
        	if((equalPriority(temp->next, temp->task->priority) == 0)){
            		run(temp->task, temp->task->burst);
			printf("%s runs to completion\n", temp->task->name);
            		nextNode = temp->next;
            		delete(&head, temp->task);
            		free(temp->task->name);
            		free(temp->task);
            		free(temp);
            		temp = nextNode;
        	}
		// Go through round robin process for each process with the same priority
        	else{
            		struct node *rrHead = head;
            		while(rrHead != NULL){
                		if(rrHead->task->priority == temp->task->priority){
					// Execute process based for time quantum
                    			if(rrHead->task->burst > QUANTUM){
                        			run(rrHead->task, QUANTUM);
                        			rrHead->task->burst = rrHead->task->burst - QUANTUM;
						rrHead = rrHead->next;
                    			}
                    			else{
                        			run(rrHead->task, rrHead->task->burst);
						printf("%s runs to completion\n", temp->task->name);
                        			nextNode = rrHead->next;
                        			delete(&head, rrHead->task);
                        			free(rrHead->task->name);
                        			free(rrHead->task);
                        			free(rrHead);
                        			rrHead = nextNode;
                    			}
                		}
				// Move to next item for round robin scheduling
                		else{
                    			rrHead = rrHead->next;
				}
			}
        	}
	}
} 


// Traverses the linked list in order to find the process with the highest
// priority and returns a pointer to it. Takes in the head of the linked lsit.
struct node *findHighestPriority(struct node *head){
        struct node *temp = head;
        struct node *highest = head;
        while(temp != NULL){
                if(temp->task->priority > highest->task->priority){
                        highest = temp;
                }
                temp = temp->next;
        }
        return highest;
}


// Determines whether a process exists with the same priority and returns
// an int value whether true or false. Takes in the head of the linked list
// and the priority of the task being checked
int equalPriority(struct node *head, int priority){
	struct node *temp = head;
	int equalPriority = 0; 
	while(temp != NULL){
		if(temp->task->priority == priority){
			equalPriority = 1;
		}
		temp = temp->next;
	}
	return equalPriority;
}
