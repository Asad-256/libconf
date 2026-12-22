#include "conf.h"
#include <stdio.h>

int main() {
    conf* example = conf_create();

    if (example == NULL) {
        fputs("Couldn't allocate new config\n", stderr);
        return 1;
    }

    if ((conf_read_file(example, "example.conf")) != 0) {
        fputs("Couldn't read example.conf", stderr);

        // Not checking failure because conf_delete() only fails when
        // the given conf pointer is NULL. Which we know isn't.
        conf_delete(example);

        return 1;
    }

    // No need to free theses since they're not allocated.

    char* user = conf_find(example, "user");
    char* password = conf_find(example, "password");

    puts("example.conf:");

    fputs("  User: ", stdout);

    if (user == NULL) {
        puts("Undefined");
    } else {
        puts(user);
    }

    fputs("  Password: ", stdout);

    if (password == NULL) {
        puts("Undefined");
    } else {
        puts(password);
    }

    conf_delete(example);

    return 0;
}
