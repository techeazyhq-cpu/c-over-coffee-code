#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#define SAFE_USER_ID 65534    /* the "nobody" account on most Linux systems */

static int drop_privileges(const uid_t user_id)
{
    if (setuid(user_id) != 0) {
        return -1;
    }
    /* Paranoid check: try to get root back. It must now fail. */
    if (user_id != 0 && setuid(0) == 0) {
        errno = EPERM;
        return -1;
    }
    return 0;
}

int main(void)
{
    printf("before: uid %d\n", (int)getuid());
    if (drop_privileges(SAFE_USER_ID) != 0) {
        const int saved_errno = errno;

        fprintf(stderr, "cannot drop privileges: %s\n", strerror(saved_errno));
        return EXIT_FAILURE;
    }
    printf("after:  uid %d\n", (int)getuid());
    return EXIT_SUCCESS;
}
