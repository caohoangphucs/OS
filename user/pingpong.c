#include <kernel/types.h>
#include <user/user.h>
#include "kernel/fcntl.h"
int main(int argc, char* argv[]) {
    int pid = fork();
    if (!pid) {
        const char child[24] = "hello from child process";
        write(1, child, sizeof(child));
    } else {
        const char parent[25] = "hello from parent process";
        write(1, parent, sizeof(parent));
            
    }
    exit(1);
}