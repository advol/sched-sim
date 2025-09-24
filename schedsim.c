#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#define MAX_TASKS 100
#define MAX_CMD_LEN 256
#define MAX_TOKENS 20

typedef struct {
    int priority;
    int burst; 
    char *command[MAX_TOKENS]
} Task;
Task tasks[MAX_TASKS]; 
int tasks_num = 0;


void tokenize(char *input, char **tokens) {
    char* token;
    char *markers = " \t\n"; 
    int i = 0;
    token = strtok(input, markers);
    while (token){
        tokens[i++] = token; 
        token = strtok(NULL, markers);
    }
    tokens[i] = NULL;
}



void priority_sort() {
    for(int i = 0; i< tasks_num; i++) {
        for (int j = i+1; j < tasks_num; j++) {
            if (tasks[i].priority > tasks[j].priority) {
                Task temp = tasks[i];
                tasks[i] = tasks[j];
                tasks[j] = temp;
            }
        }
    }
}

void burst_sort(){
    for(int i = 0; i< tasks_num; i++) {
        for (int j = i+1; j < tasks_num; j++) {
            if (tasks[i].burst > tasks[j].burst) {
                Task temp = tasks[i];
                tasks[i] = tasks[j];
                tasks[j] = temp;
            }
        }
    }
}



void wait_time() {
    int time = 0;
    printf("wait times: /n");
    for (int i=0; i < tasks_num; i++){
        printf("task %d: %d \n", i+1, time);
        time += tasks[i].burst;
    }
}

void run_tasks() {
    for (int i = 0; i< tasks_num; i++){
        pid_t pid = fork();
        if (pid==0) {
            execvp(tasks[i].command[0], tasks[i].command);
            perror("failure to exec");
            exit(1);
        }
        else{
            wait(NULL);
        }
    }
}

void read_stdin(){
    char input[512];
    printf("enter tasks: (format -> priority burst command");
    fgets(input, sizeof(input), stdin);
    char* token;
    char *markers = " \t\n";
    token = strtok(input, markers);
    while(token && tasks_num < MAX_TASKS) {
        int priority = atoi(token);
        token = strtok(NULL, markers);
        if(!token) break;
        int burst = atoi(token);
        token = strtok(NULL, markers);
        if(!token) break;
        tasks[tasks_num].priority = priority;
        tasks[tasks_num].burst = burst;
        int i =0;
        while (token && (i < MAX_TOKENS -1)){
            char *next = strtok(NULL, markers);
            tasks[tasks_num].command[i++] = token;
            if (!next || (atoi(next) > 0 && atoi(next) <= 10)){
                token = next;
                break;
            }
            token = next;
        }
        tasks[tasks_num].command[i] = NULL;
        tasks_num++;
    }
}

void read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file ) {
        perror("failure to open file");
        exit(1);
    }
    char line[512];
    while(fgets(line, sizeof(line), file)&& tasks_num < MAX_TASKS) {
        int priority, burst;
        char line[MAX_CMD_LEN];
        if(sscanf(line, "%d %d %[^\n]", &priority, &burst, line) == 3){
            tasks[tasks_num].priority = priority;
            tasks[tasks_num].burst = burst;
            tokenize(line, tasks[tasks_num].command);
            tasks_num++;    
        }
    } fclose(file);
}

int main(int argc, char *argv[]){
    int choice;
    if(argc == 2) {
        read_file(argv[1]);
    }
    else {
        read_stdin();
    }
    printf("choose algorithm: \nFCFS -> 1\nPriority -> 2\nSJF -> 3\n");
    scanf("%d", &choice);
    getchar();
    if (choice == 2) {
        priority_sort();
    }
    if (choice == 3) {
        burst_sort();
    }
    wait_time();
    printf("exec commands? (y/n)");
    char choice2;
    scanf(" %c", &choice2);
    if (choice2 == 'y') {
        run_tasks();
    }
    return 0;
}