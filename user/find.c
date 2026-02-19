#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"
#include <stdint.h>
#include "stdbool.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
char*
fmtname(char *path)
{
  static char buf[DIRSIZ+1];
  char *p;

  // Find first character after last slash.
  for(p=path+strlen(path); p >= path && *p != '/'; p--)
    ;
  p++;

  // Return blank-padded name.
  if(strlen(p) >= DIRSIZ)
    return p;
  memmove(buf, p, strlen(p));
  memset(buf+strlen(p), ' ', DIRSIZ-strlen(p));
  buf[sizeof(buf)-1] = '\0';
  return buf;
}
void find(char *path, char* key) {
    char buf[512], *p;
    int fd;
    if ((fd = open(path, O_RDONLY)) < 0) {
        printf("%s\n", "Cant open this fuckin folder");
        return;        
    }

    //get info
    struct stat st;
    if (fstat(fd, &st) < 0) {
        printf("Bro i cant read this fuckin file\n");
        close(fd);
        return;
    }

    struct dirent de;
    switch (st.type) {
        case T_FILE:
            if (strcmp(path + strlen(path) - strlen(key), key) == 0) printf("%s\n", path);
            break;
        case T_DIR:
            strcpy(buf, path);

            // We move pointer b to the last char of buff and add /
            p = buf + strlen(buf);
            *p++ = '/';
            
            while (read(fd, &de, sizeof(de)) == sizeof(de)) {
                if (de.inum == 0) continue;
                memmove(p, de.name, DIRSIZ);
                p[DIRSIZ] = 0;
                if (stat(buf, &st) < 0) {
                    printf("Cant get info of this entry, skipping\n");
                    continue;
                }
                //skip . and ..
                if (!strcmp(de.name, ".") || !strcmp(de.name, "..")) continue;

                //recusion to find file
                find(buf, key);
            }
            break;
    }
    close(fd);
     //lets interval all off node in this dir


}
int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("%s", "Usage find <directory> <keyword>");
        exit(1);
    }
    
    find(argv[1], argv[2]);
}