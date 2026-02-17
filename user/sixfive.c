#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "stdbool.h"
const char* sep = "-\t\n\r./,";
int str_len(const char* str) {
    int cnt = 0;
    while (str[cnt] != '\0') {
        cnt++;
    }
    return cnt;
}
bool isub(const char* str, char tar) {
    for (int i = 0; i<str_len(str); i++) {
        if (tar == str[i]) {
            return true;
        }
    }
    return false;
}
bool isdigit(char ch) {
    uint8 dec = ch - '0';
    return (dec >= 0  && dec <= 9);
}
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("%s", "Please use sixfive <filename>");
        exit(0);
    }
    //open file
    char* filename = argv[1];
    int fd = open(filename, O_RDONLY); 
    if (fd < 0) {
        printf("%s", "Cant open this file name");
    }

    //Read syscall, bytes is number of bytes we have already read
    char buff[512];
    int bytes = 0;
    bool flag = false;
    while ((bytes = read(fd,  buff, sizeof(buff))) > 0) {
        for (int i=0; i<bytes; i++) {

            //if its sep, set the flag
            if (isub(sep, buff[i])) {
                flag = true;
                continue;
            }
            
            //if its digit and flag is on , print it
            if (flag && isdigit(buff[i])) {
                printf("%c", buff[i]);
                if (bytes - i - 1 && !isdigit(buff[i+1])) printf("\n");
                continue;
            }

            //otherwise, set flag the false
            flag = false;
        }
    }

    exit(0);

}