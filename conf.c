#include "conf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

conf* conf_create() {
    conf* ptr = malloc(sizeof(conf));

    if (ptr == NULL) {
        return NULL;
    }

    ptr->keys = malloc(sizeof(conf_key));

    if (ptr->keys == NULL) {
        free(ptr);
        return NULL;
    }

    ptr->count = 0;
    ptr->capacity = 1;

    return ptr;
}

int conf_delete(conf* ptr) {
    if (ptr == NULL) {
        return 1;
    }

    for (int i = 0; i < ptr->count; i++) {
        free(ptr->keys[i].key);
        free(ptr->keys[i].val);
    }

    free(ptr->keys);

    free(ptr);

    return 0;
}

int conf_read_file(conf* ptr, char* fn) {
    if (ptr == NULL || fn == NULL) {
        return 1;
    }

    FILE* f = fopen(fn, "r");

    if (f == NULL) {
        return 1;
    }

    char line[64];

    while (fgets(line, 64, f)) {
        line[strcspn(line, "\n")] = '\0';

        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }

        line[strcspn(line, " ")] = '\0';

        int status = conf_add_pair(ptr, line, line + strlen(line) + 1);

        if (status != 0) {
            return 1;
        }
    }

    return 0;
}

int conf_add_pair(conf* ptr, char* key, char* val) {
    if (ptr == NULL || key == NULL || val == NULL) {
        return 1;
    }

    char* key_dup = strdup(key);

    if (key_dup == NULL) {
        return 1;
    }

    char* val_dup = strdup(val);

    if (val_dup == NULL) {
        free(key_dup);
        return 1;
    }

    ptr->count++;

    if (ptr->count > ptr->capacity) {
        int capacity = ptr->capacity * 2;

        conf_key* temp = realloc(ptr->keys, capacity * sizeof(conf_key));

        if (temp == NULL) {
            free(key_dup);
            free(val_dup);
            ptr->count--;
            return 1;
        }

        ptr->keys = temp;
        ptr->capacity = capacity;
    }

    ptr->keys[ptr->count - 1].key = key_dup;
    ptr->keys[ptr->count - 1].val = val_dup;

    return 0;
}

char* conf_find(conf* ptr, char* key) {
    if (ptr == NULL || key == NULL) {
        return NULL;
    }

    for (int i = 0; i < ptr->count; i++) {
        if (!strcmp(ptr->keys[i].key, key)) {
            return ptr->keys[i].val;
        }
    }

    return NULL;
}
