#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

#define S_C "myfifo1"
#define C_S "myfifo2"

int main() {
    char writebuf[1024], readbuf[1024];

    mkfifo(S_C, 0666);
    mkfifo(C_S, 0666);

    int s2c = open(S_C, O_RDWR); // Use O_RDWR
    int c2s = open(C_S, O_RDWR);

    printf("Enter a sentence:\n");
    fgets(writebuf, sizeof(writebuf), stdin);

    write(s2c, writebuf, strlen(writebuf)+1);

    read(c2s, readbuf, sizeof(readbuf));
    printf("Received from server: %s\n", readbuf);

    close(s2c); close(c2s);
    return 0;
}

