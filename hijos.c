#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>    // For file operations
#include <string.h>
#include <sys/wait.h> // For wait()
 
void print_genealogy(pid_t genealogy_tree[], int depth) ;

 
int main(int argc, char *argv[]) {
    // Check if source and destination file arguments are provided
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_file> <destiny_file>\n", argv[0]);
        exit(1);
    }

    int x = atoi(argv[1]);  
    int y = atoi(argv[2]);  
    int i,j = 0;
    pid_t genealogy_tree[x+1]; // pid1-pid2-pidx-pidx_(y curent)
    pid_t pid = fork();
    pid_t pid_x;

    //Init genealogy tree with hijos pid and 1st kid from 1st fork()
    genealogy_tree[0] = getppid();
    genealogy_tree[1] = getpid();
   
    
    if (pid == 0) {
        for (i = 1; i < x; i++) {
            if (pid == 0) {
                // Generate x kids
                pid = fork();
                genealogy_tree[i+1] = getpid();

                // The x proc - superfather of y proc
                if (pid == 0 && i == x-1) {
                    print_genealogy(genealogy_tree, i+1);
                    pid_x = getpid();
                    pid = fork();

                    if (getpid() == pid_x) {
                        printf("I am the superfather (PID: %d): my final children will be:\n", getpid());
                        for (j = 0; j < y; j++) {
                            if (getpid() == pid_x) {
                                pid = fork();
                                if (pid == 0) {
                                    genealogy_tree[x+1] = getpid();
                                    print_genealogy(genealogy_tree, x+1);
                                    exit(0);  // Exit the new child process
                                } else {
                                    wait(NULL);  // Parent waits for each y-child to terminate
                                }
                            }
                        }
                        exit(0);  // Exit superfather after all y-children are created and finished
                    }
                } else if (pid == 0) {
                    wait(NULL);  // Wait for the next process in the x generation
                }
            }
            wait(NULL);  // Parent waits for the whole x generation
        }
    } else {
        wait(NULL);  // Original parent waits for the first child
    }


    return 0;
}

 
void print_genealogy(pid_t genealogy_tree[], int depth) {
    int i;
    printf("I am the subchild with PID %d, my parents are: ", getpid());
    for (i = 0; i < depth; i++) {
        printf("%d ", genealogy_tree[i]);
    }
    printf("\n");
}