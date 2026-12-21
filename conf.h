#ifndef CONF_H
#define CONF_H

typedef struct {
    char* key;
    char* val;
} conf_key;

typedef struct {
    conf_key* keys;
    int count;
    int capacity;
} conf;

extern conf* conf_create();
extern int conf_delete(conf* ptr);
extern int conf_read_file(conf* ptr, char* fn);
extern int conf_add_pair(conf* ptr, char* key, char* val);
extern char* conf_find(conf* ptr, char* key);

#endif
