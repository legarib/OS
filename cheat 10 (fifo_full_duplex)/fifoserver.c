#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

#define S_C "myfifo1"
#define C_S "myfifo2"

int main() {
    char readbuf[1024], string[1024];
    int i=0, w=1, l=1;
    FILE *fp;
    
    mkfifo(S_C, 0666);
    mkfifo(C_S, 0666);

    int s2c = open(S_C, O_RDWR);  // Use O_RDWR to prevent blocking
    int c2s = open(C_S, O_RDWR);

    printf("Reading from client...\n");
    read(s2c, readbuf, sizeof(readbuf));
    printf("Received: %s\n", readbuf);

    while(readbuf[i] != '\0'){
        if(readbuf[i]==' ' || readbuf[i]=='.' || readbuf[i]==',') w++;
        if(readbuf[i]=='\n'){ l++; w++; }
        i++;
    }

    fp = fopen("server.txt","w");
    fprintf(fp,"No of Characters=%d\n",i);
    fprintf(fp,"No of Words=%d\n",w);
    fprintf(fp,"No of Lines=%d\n",l);
    fclose(fp);

    sprintf(string,"No of Characters=%d,No of Words=%d,No of Lines=%d", i, w, l);
    write(c2s, string, strlen(string)+1);

    close(s2c); close(c2s);
    return 0;
}

