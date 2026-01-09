#define LSH_RL_BUFSIZE 1024
#define LSH_TOK_BUFSIZE 64
#define LSH_TOK_DELIM " \t\r\n\a"

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// ------------- BUILT-IN COMMANDS -------------

int dsh_cd(char **args);
int dsh_help(char **args);
int dsh_exit(char **args);

// function commands and pointers
char *builtin_str[] = {
    "cd",
    "help",
    "exit"
};

int (*builtin_func[]) (char **) = {
    &dsh_cd,
    &dsh_help,
    &dsh_exit
};

int dsh_num_builtins() {
    return sizeof(builtin_str)/sizeof(char*);
}

int dsh_cd(char **args) 
{
    if (args[1] == NULL) {
        fprintf(stderr, "dsh: expected argument to \"cd\"\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("dsh");
        }
    }
    return 1;
}

int dsh_help(char **args)
{
    printf("Darryl's DSH\n");
    printf("Based on Stephen Brennan's Tutorial - Write a Shell in C\n\n");

    printf("Built-in commands:\n");
    for (int i = 0; i<dsh_num_builtins(); i++) {
        printf("    %s\n", builtin_str[i]);
    }

    return 1;
}

int dsh_exit(char **args)
{
    return 0;
}

// _____________________________________________

int dsh_launch(char **args)
{
    // define pid and status vars
    pid_t pid, wpid;
    int status;
    
    // fork and handle depending if 
    // process is child, failed or is parent
    pid = fork();
    if (pid == 0) {
        // int execvp(const char *file, char *const argv[]);
        if (execvp(args[0], args) == -1) {
            perror("dsh");
        }
        // child process must exit in the case exec fails
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        // error forking
        perror("dsh");
    } else {
        // parent process
        do {
            // pid_t waitpid(pid_t pid, int *stat_loc, int options);
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    return 1;
}

int dsh_execute(char** args)
{
    if (args[0] == NULL) {
        // empty command
        return 1;
    }

    for (int i = 0; i<dsh_num_builtins(); i++) {
        if (strcmp(args[0], builtin_str[i]) == 0) {
            return (*builtin_func[i])(args);
        }
    }
    return dsh_launch(args);
}

char **dsh_split_line(char* line)
{
    // define variables and allocate tokens
    int toksize = LSH_TOK_BUFSIZE;
    char **tokens = malloc(sizeof(char*) * toksize);
    char *token;
    int position = 0;

    // alloc error
    if (!tokens) {
        fprintf(stderr, "dsh: allocation error \n");
        exit(EXIT_FAILURE);
    }

    // main loop
    token = strtok(line, LSH_TOK_DELIM);
    while (token != NULL) {
        tokens[position] = token;
        position++;

        if (position >= toksize) {
            toksize += LSH_TOK_BUFSIZE;
            tokens = realloc(tokens, sizeof(char*) * toksize);
            if (!tokens) {
                fprintf(stderr, "dsh: allocation error \n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, LSH_TOK_DELIM);
    }

    tokens[position] = NULL;
    return tokens;
}

char *dsh_read_line(void)
{
    // define variables and allocate buffer
    int bufsize = LSH_RL_BUFSIZE;
    int position = 0;
    char *buffer = malloc(sizeof(char) * bufsize);
    int c;

    // buffer null or error
    if (!buffer) {
        fprintf(stderr, "dsh: allocation error\n");
        exit(EXIT_FAILURE);
    }

    // main loop
    while (1) {
        // Read a character
        c = getchar();

        // if EOF, replace with null char and return
        // else add to buffer
        if (c == EOF || c == '\n') {
            buffer[position] = '\0';
            return buffer;
        } else {
            buffer[position] = c;
        }
        position++;

        // if buffer overshot, realloc buffer
        if (position >= bufsize) {
            bufsize += LSH_RL_BUFSIZE;
            buffer = realloc(buffer, bufsize);
            if (!buffer) {
                fprintf(stderr, "dsh: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
    }
}

void dsh_loop(void)
{
    char *line;
    char **args;
    int status;

    do {
        printf("> ");
        line = dsh_read_line();
        args = dsh_split_line(line);
        status = dsh_execute(args);

        free(line);
        free(args);
    } while (status);
}

int main(int argc, char **argv)
{
    // Load config files, if any.

    // Run command loop.
    dsh_loop();

    // Perform any shutdown/cleanup

    return EXIT_SUCCESS;
}