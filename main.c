#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include <time.h>

typedef int MY_TYPE;

#define ROOT_NODE  2
#define LEFT_NODE  0
#define RIGHT_NODE 1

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

struct tree_node_t* init_root(MY_TYPE data);
struct tree_node_t* init_node(struct tree_node_t* parent, MY_TYPE data, uint8_t side); // side == 2 is root, side == 0 is left son, side == 1 is right son

int main() {
    char* ts = get_time();
    make_folder(ts);
    FILE* Dump_file = get_dump_file(ts);

    struct tree_node_t* parent = init_node(NULL, 52, ROOT_NODE);

    add_picture(ts, parent, Dump_file, "Родитель");

    // printf("Parent after adding picture "); print_node(parent);

    struct tree_node_t* left = init_node(parent, 42, LEFT_NODE);
    // struct tree_node_t* left = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    // left -> data = 42;
    // left -> self = left;

    struct tree_node_t* right = init_node(parent, 67, RIGHT_NODE);
    // struct tree_node_t* right = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    // right -> data = 67;
    // right -> self = right;

    // parent -> left = left;
    // parent -> right = right;

    // left -> parent = parent;
    // right -> parent = parent;

    // printf("left before adding "); print_node(left);
    // printf("Right before adding "); print_node(right);
    
    add_picture(ts, parent, Dump_file, "Приклеил");

    // printf("left after adding "); print_node(left);
    // printf("Right after adding "); print_node(right);
    
    struct tree_node_t* leftleft = init_node(left, 34, LEFT_NODE);
    // struct tree_node_t* leftleft = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    // leftleft -> data = 34;
    // leftleft -> self = leftleft;

    // left -> left = leftleft;

    // leftleft -> parent = left;
    
    add_picture(ts, parent, Dump_file, "Приклеил ещё");

    free(parent);
    free(left);
    free(right);
    free(leftleft); // потом придумай деструктор дерева - сначала free детей, потом родителей
    end(ts, Dump_file); 
    return 0;
}

struct tree_node_t* init_node(struct tree_node_t* parent, MY_TYPE data, uint8_t side) {
    struct tree_node_t* node = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));

    node -> parent = parent;
    node -> data = data;
    node -> self = node;

    if(side == 0)      parent -> left  = node;
    else if(side == 1) parent -> right = node;
    else if(side != 2) { // обработка некорректного значения side 
        printf("Your side is not correct! 2 is root, 0 is left and 1 is right"
               "but you gave init_node funcion side: %d. Node %p  with data %d and parent %p has been deleted, function returned NULL\n",
                                                   side,    node,         data,        parent);
        free(node);
        return NULL;
    } 
    return node;
}

void end(char* ts, FILE* Dump_file) {
    free(ts);
    fclose(Dump_file);
}

void print_node(struct tree_node_t* node) {
    printf("Node: self %p, parent %p, data %d, left %p, right %p\n\n", node, node -> parent, node -> data, node -> left, node -> right);
    return;
}