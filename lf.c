#include <stddef.h>
#define _GNU_SOURCE

#include <fcntl.h>
#include <stdint.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdio.h>


#define SIZE 4096

struct linux_dirent64
{
    uint64_t d_inode;
    int64_t  d_offset;
    unsigned short d_reclen;
    unsigned char d_type;
    char d_name[];
};

int 
ofile(const char * name)
{
    int fd = open(name, O_RDONLY | O_DIRECTORY);

    return fd;
}

int rfile(int fd)
{
    if (fd < 0) { return 1; }
    char BUF[SIZE];
    char files[512][256];
    size_t c = 0;
    size_t m = 0;
    long bytes;
    while ((bytes = syscall(217, fd, BUF, sizeof(BUF))) > 0)
    {
        for (long bpos = 0; bpos < bytes;)
        {
            struct linux_dirent64 *d = (struct linux_dirent64 *)(BUF + bpos);
            if (d->d_name[0] != '.' && c < 512) {
                size_t length = strlen(d->d_name);
                if (length < 256)
                {
                    memcpy(files[c], d->d_name, length + 1);
                    if (length > m)
                    {
                        m = length;
                    }
                    c++;
                }
            }

            bpos += d->d_reclen;
        }
    }

    int cols = 4;

    for (size_t i = 0; i < c; i++) {
        printf("%-*s", (int)(m + 2), files[i]);
        if ((i + 1) % cols == 0 || i + 1 == c) {
            putchar('\n');
        }
    }

    close(fd);
    return 0;
}


int 
main(int argc, char * argv[])
{
    for (int idx = 1; idx < argc; idx++)
    {
        const char * path = (argc > 1) ? argv[idx] : ".";

        int fd = ofile(path);
        if (fd < 0) { continue; }
        rfile(fd);
    }
    return 0;
}


