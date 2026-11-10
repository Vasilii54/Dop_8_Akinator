#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <time.h>

typedef int MY_TYPE;

struct tree_node_t {
    MY_TYPE data;
    struct tree_node_t* left;
    struct tree_node_t* right;
    struct tree_node_t* parent;
};

#include "graphical_dump.c"

void end(char* ts, FILE* Dump_file);

int main() {
    char* ts = get_time();
    make_folder(ts);
    FILE* Dump_file = get_dump_file(ts);

    struct tree_node_t parent = {};
    parent.data = 52;
    
    add_picture(ts, &parent, Dump_file, "First");

    struct tree_node_t left = {};
    left.data = 42;

    struct tree_node_t right = {};
    right.data = 67;

    parent.left = &left;
    parent.right = &right;

    left.parent = &parent;
    right.parent = &parent;
    
    add_picture(ts, &parent, Dump_file, "Prikleil");

    // struct tree_node_t leftleft = {};
    // leftleft.data = 34;

    // left.left = &leftleft;

    // leftleft.parent = &left;
    
    // add_picture(ts, &parent, Dump_file, "Prikleil twice");

    end(ts, Dump_file);
    return 0;
}

void end(char* ts, FILE* Dump_file) {
    free(ts);
    fclose(Dump_file);
}
