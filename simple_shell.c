/*
project: 01
author: Michael Moore 
email: mmoore10@umbc.edu
student id: SJ50413
description: a simple linux shell designed to perform basic linux commands
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>
#include "utils.h"

/*
In this project, you are going to implement a number of functions to 
create a simple linux shell interface to perform basic linux commands
*/


int user_prompt_loop();
char* get_user_command();
char** parse_command(char* command);
void execute_command(char** parsed_command);
void print_proc(char** parsed_command);


int main(int argc, char **argv)
{
    /*
    Write the main function that checks the number of argument passed to ensure 
    no command-line arguments are passed; if the number of argument is greater 
    than 1 then it must display an error message to stderr stating that arguments 
	are not supported, then reprompt user again, otherwise call the user_prompt_loop()
	function to get user input repeatedly until the user enters the "exit" command.
    */

	if(argc > 1){
		fprintf(stderr, "No arguments are supported\n");
	}
	else{
		user_prompt_loop();
	}
	return 0;
}


/*
user_prompt_loop():
Get the user input using a loop until the user exits, prompting the user for a command.
Gets command and sends it to a parser, then compares the first element to the two
different commands ("/proc", and "exit"). If it's none of the commands, 
send it to the execute_command() function. If the user decides to exit, then exit 0 or exit 
with the user given value. 
*/

int user_prompt_loop()
{
    /*
    loop:
        1. prompt the user to type command by printing >>
        2. get the user input using get_user_command() function 
        3. parse the user input using parse_command() function 
        Example: 
            user input: "ls -la"
            parsed output: ["ls", "-la", NULL]
        4. compare the first element of the parsed output to "/proc"and "exit"
        5. if the first element is "/proc" then you have the open the /proc file system 
           to read from it
            i) concat the full command:
                Ex: user input >>/proc /process_id_no/status
                    concated output: /proc/process_id_no/status
            ii) read from the file line by line. you may user fopen() and getline() functions
            iii) display the following information according to the user input from /proc
                a) Get the cpu information if the input is /proc/cpuinfo
                - Cpu Mhz
                - Cache size
                - Cpu cores
                - Address sizes
                b) Get the number of currently running processes from /proc/loadavg
                c) Get how many seconds your box has been up, and how many seconds it has been idle from /proc/uptime
                d) Get the following information from /proc/process_id_no/status
                - the vm size of the virtual memory allocated the vbox 
                - the most memory used vmpeak 
                - the process state
                - the parent pid
                - the number of threads
                - number of voluntary context switches
                - number of involuntary context switches
                e) display the list of environment variables from /proc/process_id_no/environ
                f) display the performance information if the user input is /proc/process_id_no/sched
        6. if the first element is "exit" the use the exit() function to terminate the program
        7. otherwise pass the parsed command to execute_command() function 
        8. free the allocated memory using the free() function
    */

    /*
    Functions you may need: 
        get_user_command(), parse_command(), execute_command(), strcmp(), strcat(), 
        strlen(), strncmp(), fopen(), fclose(), getline(), isdigit(), atoi(), fgetc(), 
        or any other useful functions
    */

	// initialize variables
        char* command;
        char** parsed_command;

        while(1){
                printf("$ ");
                command = get_user_command();
                parsed_command = parse_command(command);
		if(strcmp(parsed_command[0], "exit") == 0){
                        int i = 0;
                        while(parsed_command[i] != NULL){
                                free(parsed_command[i]);
                                i++;
                        }
                        free(parsed_command);
                        free(command);
			exit(0);
		}
		else if(strcmp(parsed_command[0], "/proc") == 0){
                        
                }
		else if(strcmp(parsed_command[0], "cd") == 0){
			if(parsed_command[1] == NULL){
				chdir(getenv("HOME"));
			}
			else{
				if(chdir(parsed_command[1]) == -1){
					printf("Directory does not exist");
				}
			}
			int i = 0;
                        while(parsed_command[i] != NULL){
                                free(parsed_command[i]);
                                i++;
                        }
                        free(parsed_command);
                        free(command);
		}
		else{
			execute_command(parsed_command);
			int i = 0;
			while(parsed_command[i] != NULL){
				free(parsed_command[i]);
				i++;
			}
			free(parsed_command);
			free(command);
		}
        }
	return 0;
}

/*
get_user_command():
Take input of arbitrary size from the user and return to the user_prompt_loop()
*/

char* get_user_command()
{
    /*
    Functions you may need: 
        malloc(), realloc(), getline(), fgetc(), or any other similar functions
    */

	char* command = NULL;
        char* tmp = NULL;
        size_t size = 0;
        size_t index = 0;
        int chunk = 10;
        int ch = EOF;

        while(ch){
                ch = getc(stdin);
                if(ch == EOF || ch == '\n')
                        ch = 0;
                if(size <= index){
                        size += chunk;
                        tmp = realloc(command, size);
                        if(!tmp){
                                free(command);
                                command = NULL;
                                break;
                        }
			command = tmp;
                }
                command[index++] = ch;
        }
        return command;
}

/*
parse_command():
Take command grabbed from the user and parse appropriately.
Example: 
    user input: "ls -la"
    parsed output: ["ls", "-la", NULL]
Example: 
    user input: "echo     hello                     world  "
    parsed output: ["echo", "hello", "world", NULL]
*/

char** parse_command(char* command)
{
    /*
    Functions you may need: 
        malloc(), realloc(), free(), strlen(), first_unquoted_space(), unescape()
    */
	char** parsed = NULL; // Holds the parsed command
	char* item = NULL; // Holds the current item from the parsed command
	int index = 0;	// Index of the parsed variable 
	item = strtok(command, " "); // Tokenizes the first item of the command
	while(item != NULL){
		// Allocates memory for each item and adds it to the parsed array
		parsed = (char**)realloc(parsed, (index + 1) * sizeof(char*));
		parsed[index] = (char*)malloc((strlen(item) + 1) * sizeof(char));
		strcpy(parsed[index], item);
		index++;
		item = strtok(NULL, " ");
	}

	// Add NULL to the end of the array
	parsed = (char**)realloc(parsed, (index + 1) * sizeof(char*));
	parsed[index] = NULL;

	return parsed; // Return parsed command
}

/*
execute_command():
Execute the parsed command if the commands are neither /proc nor exit;
fork a process and execute the parsed command inside the child process
*/

void execute_command(char** parsed_command)
{
    /*
    Functions you may need: 
        fork(), execvp(), waitpid(), and any other useful function
    */

    	pid_t pid = fork();
	if(pid == -1){
		printf("\nFailed to fork child process\n");
		return;
	}
	else if(pid == 0){
		if(execvp(parsed_command[0], parsed_command) < 0){
			printf("\nCouldn't execute command\n");
		}
		exit(0);
	}
	else{
		wait(NULL);
		return;
	}
}


void print_proc(char** parsed_command){
	if(strcmp(parsed_command[0], "/cpuinfo") == 0){
	}
	if(strcmp(parsed_command[0], "/loadavg") == 0){
	}
	if(strcmp(parsed_command[0], "/filesystems") == 0){
	}
	if(strcmp(parsed_command[0], "/mounts") == 0){
	}
	if(strcmp(parsed_command[0], "/pid/status") == 0){
	}
	if(strcmp(parsed_command[0], "/pid/eviron") == 0){
	}
	if(strcmp(parsed_command[0], "/pid/sched") == 0){
	}
}
