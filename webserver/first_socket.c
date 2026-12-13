#include <stdio.h>
#include <sys/socket.h>

int main()
{

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        return 1;
    }

    printf("Socket created, FD: %d\n", server_fd);

    return 0;
}