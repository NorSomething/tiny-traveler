#include <stdio.h>
#include <stdlib.h>

int main() {

    FILE *fptr;
    FILE *fWrite;

    char *s;
    int i;
    char output_buffer[10000];

    //popen executes the command by creating a pipe between calling process => executes the command by passing it to a new func
    fptr = popen("termux-location -r once -p network", "r");

    //if sosmething goes wrong
    if (fptr == NULL) {
        perror("popen");
        return 1;
    }
    
    //reading output
    while (fgets(output_buffer, sizeof(output_buffer), fptr) != NULL) {
        printf("%s", output_buffer);
    }

    pclose(fptr); //closing pipe

    return 0;
}