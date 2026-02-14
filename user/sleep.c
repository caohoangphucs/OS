#include <kernel/types.h>
#include <user/user.h>
#include "kernel/fcntl.h"
int main(int argc, char* argv[]) {
    char *str = argv[1];
    int second = atoi(str);
    int ticks = second * 10;
    pause(ticks);
    exit(0);   
}