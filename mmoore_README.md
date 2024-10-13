## Info
Author: Michael Moore
ID: SJ50413
Email: mmoore10@umbc.edu
Section: 2

## Source code and resources used
Hill, D. (2014, May 8). C Input Strings of Variable Length. YouTube. https://www.youtube.com/watch?v=hiCfSWkE7oU 

GeeksforGeeks. (2024, October 11). Making your own linux shell in C. https://www.geeksforgeeks.org/making-linux-shell-c/ 

## Simple Shell Execution
The simple shell can be compiled by simply using the "make" command. Then it can
be executed by using the ./simple_shell command, no arguments are supported.
The user will then be prompted to input a command. The shell supports simple Unix
commands such as ls, cd, mkdir, etc and can take multiple arguments. The shell
also supports the cd command (in class we were told it would be required, then later
later it was not required). The shell uses the exit function, with or without 
arguments. 

## Scheduling algorithms Execution
The scheduling algroithm files are all compiled seperately. They can be compiled
by using the make command followed by an argument with the type of algorithm
such as sjf or fcfs. Then they can be run by using ./"algorithm type" schedule.txt.
The program takes in the schedule text file and will print out the scheduling
as it executes. 

## Part one method
For part one i started with the argument error message as it would be the easiest
to implement. From there I moved onto reading in the command and focusing on 
dynamic memory allocation as that is where I have struggled in the past. The once commands could be read in I made the parser and used the parsed
command in the execute command function. Once that was completed I focused 
on the exit command and making sure everything exited correctly, memory
was freed and that the commands all worked together. 

## Part two method
For the proc file function I basically decided that instead of using the parser 
I could just take in the raw command and use it to open the proc file. 
Then I would read that line by line and output the information to the user 
like it does in the video example. 

## Part three method
For part three I started by going through all files in the scheduling algorithms
directory to make sure I understood what was in them, how they worked, and
how I would need them for implementation. After that I started working on the fcfs 
algorithm which ended up not being very difficult. After that I decided to use the skeleton file given to us for fcfs to implement other algorithms 
to stay organized. I went from least to most complex as some of the simpler algorithms helped me develop the other more complex algorithms.

 
