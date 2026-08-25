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
 * Description: Fills a sockaddr_in structure with the IPv4 address and port
 *              number provided as command line arguments.
 * Input: server_address - pointer to the sockaddr_in structure to initialize
 *        ip_address - IPv4 address in dot notation
 *        port_string - port number as a string
 * Output: None
 * Assumptions: All inputs are valid and non-NULL.
 */
void initialize_server_address(struct sockaddr_in *server_address,
                               const char *ip_address,
                               const char *port_string) {
    server_address->sin_family = AF_INET;
    server_address->sin_port = htons(atoi(port_string));
    server_address->sin_addr.s_addr = inet_addr(ip_address);
}

/*
 * Function: send_message_to_server
 * Description: Sends the given message through the connected socket.
 * Input: socket_fd - connected socket descriptor
 *        message - message to send
 * Output: true if the message was sent successfully, otherwise false
 * Assumptions: socket_fd is a valid connected socket and message is non-NULL.
 */
bool send_message_to_server(int socket_fd, const char *message) {
    ssize_t bytes_sent = send(socket_fd, message, strlen(message), 0);

    if (bytes_sent < 0) {
        return false;
    }

    return true;
}

/*
 * Function: main
 * Description: Creates a client socket, connects to a server using the IP
 *              address and port number from the command line, sends a short
 *              text message, closes the socket, and terminates gracefully.
 * Input: argc - number of command line arguments
 *        argv - array of command line argument strings
 * Output: Returns 0 on success and 1 on failure
 * Assumptions: Valid input is provided as specified by the assignment.
 */
int main(int argc, char *argv[]) {
    int socket_fd;
    struct sockaddr_in server_address;
    int connection_result;
    bool send_result;

    if (argc != 4) {
        printf("Error: invalid number of command line arguments\n");
        return 1;
    }

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        printf("Error: socket failed\n");
        return 1;
    }

    memset(&server_address, 0, sizeof(server_address));
    initialize_server_address(&server_address, argv[1], argv[2]);

    connection_result = connect(socket_fd,
                                (struct sockaddr *)&server_address,
                                sizeof(server_address));
    if (connection_result < 0) {
        printf("Error: connect failed\n");
        close(socket_fd);
        return 1;
    }

    send_result = send_message_to_server(socket_fd, argv[3]);
    if (!send_result) {
        printf("Error: send failed\n");
        close(socket_fd);
        return 1;
    }

    if (close(socket_fd) < 0) {
        printf("Error: close failed\n");
        return 1;
    }

    return 0;
}
