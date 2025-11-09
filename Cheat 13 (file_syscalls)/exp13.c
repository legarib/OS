#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int fd;
    char buffer[100];
    ssize_t bytesRead, bytesWritten;

    // 1. Open or create the file
    fd = open("sample.txt", O_CREAT | O_RDWR, 0644);
    if (fd == -1) {
        perror("Error opening/creating file");
        exit(1);
    }
    printf("File opened successfully (fd = %d)\n", fd);

    // 2. Write data to file
    char data[] = "Hello, this is a file handling system call demo.\n";
    bytesWritten = write(fd, data, strlen(data));  // write exact length
    if (bytesWritten == -1) {
        perror("Error writing to file");
        close(fd);
        exit(1);
    }
    printf("Data written successfully (%ld bytes)\n", bytesWritten);

    // 3. Move file offset to the beginning
    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("Error using lseek");
        close(fd);
        exit(1);
    }

    // 4. Read data from file
    bytesRead = read(fd, buffer, sizeof(buffer) - 1);
    if (bytesRead == -1) {
        perror("Error reading file");
        close(fd);
        exit(1);
    }
    buffer[bytesRead] = '\0';
    printf("Data read from file:\n%s", buffer);

    // 5. Close file
    if (close(fd) == -1) {
        perror("Error closing file");
        exit(1);
    }
    printf("\nFile closed successfully.\n");

    return 0;
}

