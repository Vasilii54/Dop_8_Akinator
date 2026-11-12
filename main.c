#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <time.h>

typedef int MY_TYPE;

struct tree_node_t {
    MY_TYPE data;
    struct tree_node_t* self;
    struct tree_node_t* left;
    struct tree_node_t* right;
    struct tree_node_t* parent;
};

#include "graphical_dump.c"

void end(char* ts, FILE* Dump_file);
void print_node(struct tree_node_t* node);

int main() {
    char* ts = get_time();
    make_folder(ts);
    FILE* Dump_file = get_dump_file(ts);

    struct tree_node_t* parent = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    parent -> data = 52;
    parent -> self = parent;

    add_picture(ts, parent, Dump_file, "Родитель");

    // printf("Parent after adding picture "); print_node(parent);

    struct tree_node_t* left = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    left -> data = 42;
    left -> self = left;

    struct tree_node_t* right = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    right -> data = 67;
    right -> self = right;

    parent -> left = left;
    parent -> right = right;

    left -> parent = parent;
    right -> parent = parent;

    // printf("left before adding "); print_node(left);
    // printf("Right before adding "); print_node(right);
    
    add_picture(ts, parent, Dump_file, "Приклеил");

    // printf("left after adding "); print_node(left);
    // printf("Right after adding "); print_node(right);
    
    struct tree_node_t* leftleft = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    leftleft -> data = 34;
    leftleft -> self = leftleft;

    left -> left = leftleft;

    leftleft -> parent = left;
    
    add_picture(ts, parent, Dump_file, "Приклеил ещё");

    free(parent);
    free(left);
    free(right);
    end(ts, Dump_file); // потом придумай деструктор дерева - сначала free детей, потом родителей
    return 0;
}

void end(char* ts, FILE* Dump_file) {
    free(ts);
    fclose(Dump_file);
}

void print_node(struct tree_node_t* node) {
    printf("Node: self %p, parent %p, data %d, left %p, right %p\n\n", node, node -> parent, node -> data, node -> left, node -> right);
    return;
}