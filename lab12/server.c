#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

/*
 * Function: initialize_server_address
 * Description: Initializes the sockaddr_in structure for the server socket
 *              using the provided port number.
 * Input: server_address - pointer to the sockaddr_in structure to initialize
 *        port_string - port number as a string
 * Output: None
 * Assumptions: Inputs are valid and non-NULL.
 */
void initialize_server_address(struct sockaddr_in *server_address,
                               const char *port_string) {
    server_address->sin_family = AF_INET;
    server_address->sin_port = htons(atoi(port_string));
    server_address->sin_addr.s_addr = htonl(INADDR_ANY);
}

/*
 * Function: main
 * Description: Creates a simple server that accepts one connection, receives
 *              one message, prints it to standard output, closes sockets,
 *              and terminates gracefully.
 * Input: argc - number of command line arguments
 *        argv - array of command line argument strings
 * Output: Returns 0 on success and 1 on failure
 * Assumptions: Valid input is provided.
 */
int main(int argc, char *argv[]) {
    int listen_fd;
    int client_fd;
    struct sockaddr_in server_address;
    char buffer[81];
    ssize_t bytes_received;

    if (argc != 2) {
        printf("Usage: ./server.out <port>\n");
        return 1;
    }

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        printf("Error: socket failed\n");
        return 1;
    }

    memset(&server_address, 0, sizeof(server_address));
    initialize_server_address(&server_address, argv[1]);

    if (bind(listen_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        printf("Error: bind failed\n");
        close(listen_fd);
        return 1;
    }

    if (listen(listen_fd, 1) < 0) {
        printf("Error: listen failed\n");
        close(listen_fd);
        return 1;
    }

    client_fd = accept(listen_fd, NULL, NULL);
    if (client_fd < 0) {
        printf("Error: accept failed\n");
        close(listen_fd);
        return 1;
    }

    memset(buffer, 0, sizeof(buffer));
    bytes_received = recv(client_fd, buffer, 80, 0);
    if (bytes_received < 0) {
        printf("Error: recv failed\n");
        close(client_fd);
        close(listen_fd);
        return 1;
    }

    buffer[bytes_received] = '\0';
    printf("The server received: %s\n", buffer);

    if (close(client_fd) < 0) {
        printf("Error: close failed\n");
        close(listen_fd);
        return 1;
    }

    if (close(listen_fd) < 0) {
        printf("Error: close failed\n");
        return 1;
    }

    return 0;
}
