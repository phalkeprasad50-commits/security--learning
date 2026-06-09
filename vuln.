#include <stdio.h>
#include <string.h>
#include <unistd.h>

void secret() {
    printf("*** secret function called! ***\n");
}

void vulnerable() {
    char buf[16];
    printf("buf is at: %p\n", buf);
    printf("secret is at: %p\n", secret);
    read(0,buf,100);
    printf("You entered: %s\n", buf);
}

int main() {
    vulnerable();
    return 0;
}
