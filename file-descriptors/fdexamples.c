#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

#define BUFFER_SIZE 10

ssize_t check_syscall(ssize_t result, const char *operation)
{
    // if a system call fails  it returns -1
    if (result == -1)
    {
        perror(operation);
        exit(EXIT_FAILURE);
    }

    return result;
}

int main()
{

    // ten bytes on the text file
    char buffer[BUFFER_SIZE + 1];

    // content of the text file: "some word"
    int filefd = check_syscall(open("path", O_RDWR), "open");

    printf("\n%d\n", filefd); // prints the file descriptor number

    // it uses the filefd to read the file content, and put it on the buffer
    ssize_t bytes_read = check_syscall(read(filefd, buffer, BUFFER_SIZE), "read");

    // since it is a string a null terminator is added
    buffer[bytes_read] = '\0';

    printf("%zd\n", bytes_read); // prints the amount of read bytes
    printf("%s", buffer);        // prints the buffer content, which is the file content

    char new_content_buffer[] = "\nnew content appended\n";

    // if no fail occurr the txt file should have the new line added
    check_syscall(write(filefd, new_content_buffer, sizeof(new_content_buffer) - 1), "write");

    // we can close the file descriptor

    // returns zero if successfully close the file descriptor
    check_syscall(close(filefd), "close");
    return 0;
}