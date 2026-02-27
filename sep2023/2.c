#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <pwd.h>
#include <fcntl.h>
#include <grp.h>
#include <unistd.h>

#define check_error(cond, msg)\
do{\
    if(!(cond)){\
        perror(msg);\
        fprintf(stderr, "FILE: %s\nLINE: %d\n", __FILE__, __LINE__);\
        exit(EXIT_FAILURE);\
    }\
}while(0)

int getgrouplist(const char *user, gid_t group, gid_t *groups, int *ngroups);


int main(int argc, char **argv){
    check_error(argc >= 2, "usage: ./a.out f1 f2 ... fN");

    struct passwd *pwd;
    struct stat sb;
    int fd;
    int groupnum = 0;
    for(int i = 1; i < argc; i++){
        fd = open(argv[i], O_RDONLY);
        if(fd == -1){
            printf("%s: nepostojeci fajl\n", argv[i]);
            continue;
        }

        check_error(fstat(fd, &sb) != -1, "fstat");
        close(fd);
        pwd = getpwuid(sb.st_uid);
        groupnum = 0;
        getgrouplist(pwd->pw_name, pwd->pw_gid, NULL, &groupnum);
        gid_t *group = malloc(groupnum * sizeof(gid_t));
        check_error(group != NULL, "malloc");
        getgrouplist(pwd->pw_name, pwd->pw_gid, group, &groupnum);



        printf("%s: ", pwd->pw_name);
        for(int i = 0; i < groupnum; i++){
            printf("%d ", group[i]);
        }
        free(group);
        printf("\n");
    }

    return 0;
}