#include <kernel/types.h>
#include <user/user.h>
#include "kernel/fcntl.h"
char buff[512];
void nigga(int fd) {
    int bytes;
    char nigga[5] = {'n', 'i', 'g', 'g', 'a'};
    while ((bytes = read(fd, buff, sizeof(buff))) > 0) {
        for (int i=0; i<bytes; i++) {
            if (buff[i] != ' ') {
                buff[i] = nigga[i%5];
            }
        }
        write(1, buff, bytes);
    }
}
int main(int argc, char *argv[]) {
    int fd = open(argv[1], O_RDONLY);
    nigga(fd);
}