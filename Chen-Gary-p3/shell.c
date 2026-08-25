#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>
#include <limits.h>
#include <pwd.h>

#define MAX_CMD_LENGTH 4096
#define MAX_ARGS 100

char current_dir[PATH_MAX];
char home_dir[PATH_MAX];
char display_dir[PATH_MAX];

// Forward declarations
void update_prompt(void);
void change_directory(char *path);

/**
 * @brief Initialize shell with home directory and set up prompt
 */
void init_shell() {
    struct passwd *pw = getpwuid(getuid());
    if (pw == NULL) {
        perror("getpwuid");
        exit(EXIT_FAILURE);
    }
    strncpy(home_dir, pw->pw_dir, PATH_MAX);
    chdir(home_dir);
    update_prompt();
}

/**
 * @brief Update the current working directory display
 */
void update_prompt(void) {
    if (getcwd(current_dir, PATH_MAX) == NULL) {
        perror("getcwd");
        exit(EXIT_FAILURE);
    }

    if (strstr(current_dir, home_dir) == current_dir) {
        snprintf(display_dir, PATH_MAX, "~%s", current_dir + strlen(home_dir));
    } else {
        strncpy(display_dir, current_dir, PATH_MAX);
    }
}

/**
 * @brief Parse command into arguments
 */
int parse_command(char *input, char *args[]) {
    int i = 0;
    char *token = strtok(input, " \t\n");

    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL;
    return i;
}

/**
 * @brief Handle input/output redirection
 */
int handle_redirection(char *args[]) {
    int i = 0;
    int in_fd = -1, out_fd = -1;

    while (args[i] != NULL) {
        if (strcmp(args[i], "<") == 0) {
            if (args[i+1] == NULL) return -1;
            if ((in_fd = open(args[i+1], O_RDONLY)) < 0) return -1;
            dup2(in_fd, STDIN_FILENO);
            close(in_fd);
            args[i] = NULL;
        }
        else if (strcmp(args[i], ">") == 0) {
            if (args[i+1] == NULL) return -1;
            if ((out_fd = open(args[i+1], O_WRONLY|O_CREAT|O_TRUNC, 0644)) < 0) return -1;
            dup2(out_fd, STDOUT_FILENO);
            close(out_fd);
            args[i] = NULL;
        }
        else if (strcmp(args[i], ">>") == 0) {
            if (args[i+1] == NULL) return -1;
            if ((out_fd = open(args[i+1], O_WRONLY|O_CREAT|O_APPEND, 0644)) < 0) return -1;
            dup2(out_fd, STDOUT_FILENO);
            close(out_fd);
            args[i] = NULL;
        }
        i++;
    }
    return 0;
}

/**
 * @brief Execute a pipeline (command1 | command2)
 */
void execute_pipeline(char *args1[], char *args2[]) {
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return;
    }

    pid_t pid1 = fork();
    if (pid1 == 0) {  // First child process (writes to pipe)
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);

        execvp(args1[0], args1);
        perror("execvp");
        exit(EXIT_FAILURE);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {  // Second child process (reads from pipe)
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);

        execvp(args2[0], args2);
        perror("execvp");
        exit(EXIT_FAILURE);
    }

    // Parent process
    close(pipefd[0]);
    close(pipefd[1]);
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
}

/**
 * @brief Change directory
 */
void change_directory(char *path) {
    if (path == NULL || strcmp(path, "~") == 0) {
        path = home_dir;
    } else if (strncmp(path, "~/", 2) == 0) {
        char full_path[PATH_MAX];
        snprintf(full_path, PATH_MAX, "%s%s", home_dir, path + 1);
        path = full_path;
    }

    if (chdir(path) == -1) {
        perror("cd");
    }
    update_prompt();
}

/**
 * @brief Execute a single command
 */
void execute_command(char *args[]) {
    pid_t pid = fork();
    if (pid == 0) {  // Child process
        if (handle_redirection(args) == -1) {
            exit(EXIT_FAILURE);
        }
        execvp(args[0], args);
        perror("execvp");
        exit(EXIT_FAILURE);
    }
    else if (pid > 0) {  // Parent process
        waitpid(pid, NULL, 0);
    }
    else {
        perror("fork");
    }
}

int main() {
    init_shell();
    setbuf(stdout, NULL);

    char input[MAX_CMD_LENGTH];
    char *args[MAX_ARGS];

    while (1) {
        printf("1730sh:%s$ ", display_dir);
        if (fgets(input, MAX_CMD_LENGTH, stdin) == NULL) {
            printf("\n");
            break;  // Exit on EOF (Ctrl+D)
        }

        // Skip empty input
        if (strlen(input) <= 1) continue;
        input[strlen(input)-1] = '\0';  // Remove newline

        int argc = parse_command(input, args);
        if (argc == 0) continue;

        // Handle exit command
        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        // Handle cd command
        if (strcmp(args[0], "cd") == 0) {
            change_directory(args[1]);
            continue;
        }

        // Check for pipeline
        int pipe_pos = -1;
        for (int i = 0; args[i] != NULL; i++) {
            if (strcmp(args[i], "|") == 0) {
                pipe_pos = i;
                args[i] = NULL;
                break;
            }
        }

        if (pipe_pos > 0) {
            // Split into two commands
            char *cmd1[MAX_ARGS];
            char *cmd2[MAX_ARGS];

            memcpy(cmd1, args, pipe_pos * sizeof(char*));
            cmd1[pipe_pos] = NULL;

            for (int i = 0; args[pipe_pos+1+i] != NULL; i++) {
                cmd2[i] = args[pipe_pos+1+i];
                cmd2[i+1] = NULL;
            }

            execute_pipeline(cmd1, cmd2);
        }
        else {
            execute_command(args);
        }
    }

    return EXIT_SUCCESS;
}
