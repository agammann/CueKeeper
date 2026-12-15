#ifndef LINUX_SOCKET_H
#define LINUX_SOCKET_H

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>

static inline void ck_linux_socket_hint(void)
{
    int saved_errno = errno;
    if (saved_errno == EACCES || saved_errno == EPERM) {
        fputs("Follow the prerecorded Linux trace at "
              "https://github.com/agammann/CueKeeper#prerecorded-linux-trace\n", stderr);
        errno = saved_errno;
    }
}

static inline int ck_linux_socket_address(struct sockaddr_un *address)
{
    const char *path = getenv("CUEKEEPER_SOCKET");
    if (path == NULL || path[0] == '\0') {
        errno = EINVAL;
        return -1;
    }
    if (strlen(path) >= sizeof(address->sun_path)) {
        errno = ENAMETOOLONG;
        return -1;
    }

    *address = (struct sockaddr_un){.sun_family = AF_UNIX};
    strcpy(address->sun_path, path);
    return 0;
}

#endif
