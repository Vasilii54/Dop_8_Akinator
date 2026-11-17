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

#define LEN_TREE 30

struct tree_node_t {
    MY_TYPE data;
    struct tree_node_t* self;
    struct tree_node_t* left;
    struct tree_node_t* right;
    struct tree_node_t* parent;
};

#include "graphical_dump.c"

void end(struct tree_node_t* parent, char* ts, FILE* Dump_file);
void print_node(struct tree_node_t* node);
void free_tree(struct tree_node_t* node);

struct tree_node_t* init_root(MY_TYPE data);
struct tree_node_t* init_node(struct tree_node_t* parent, MY_TYPE data, uint8_t side); // side == 2 is root, side == 0 is left son, side == 1 is right son

void write_tree_in_file     (struct tree_node_t* parent, FILE* output);
void write_tree_in_file_pre (struct tree_node_t* parent, FILE* output);
void write_tree_in_file_post(struct tree_node_t* parent, FILE* output);
// TODO: запись дерева в файл в префиксной и других формах, чтение из этого файла.

int main() {
    char* ts = get_time();
    make_folder(ts);
    FILE* Dump_file = get_dump_file(ts);

    struct tree_node_t* parent = init_node(NULL, 52, ROOT_NODE);
    add_picture(ts, parent, Dump_file, "Родитель");
    struct tree_node_t* left = init_node(parent, 42, LEFT_NODE);
    struct tree_node_t* right = init_node(parent, 67, RIGHT_NODE);
    add_picture(ts, parent, Dump_file, "Приклеил");
    struct tree_node_t* leftleft = init_node(left, 34, LEFT_NODE);
    add_picture(ts, parent, Dump_file, "Приклеил ещё");

    FILE* output_pre = fopen("./tree1_pre.txt", "w");
    write_tree_in_file_pre(parent, output_pre);
    fclose(output_pre);

    FILE* output_post = fopen("./tree1_post.txt", "w");
    write_tree_in_file_post(parent, output_post);
    fclose(output_post);

    FILE* output = fopen("./tree1.txt", "w");
    write_tree_in_file(parent, output);
    fclose(output);

    struct tree_node_t* tree[LEN_TREE] = {};
    tree[0] = init_node(NULL, 1, ROOT_NODE);
    // struct tree_node_t* sec_parent = init_node(NULL, 0, ROOT_NODE);
    for(int i = 1; i < 21; ++i) {
        tree[i] = init_node(tree[i / 2], i, i % 2);
        // add_picture(ts, tree[0], Dump_file, "");
    }

    FILE* output2_pre = fopen("./tree2_pre.txt", "w");
    write_tree_in_file_pre(tree[0], output2_pre);
    fclose(output2_pre);

    FILE* output2 = fopen("./tree2.txt", "w");
    write_tree_in_file(tree[0], output2);
    fclose(output2);

    free_tree(tree[0]);
    end(parent, ts, Dump_file); 
    return 0;
}

void write_tree_in_file(struct tree_node_t* parent, FILE* output) {
    fprintf(output, "(", parent -> data);
    if(parent ->  left) write_tree_in_file(parent ->  left, output);
    fprintf(output, "%d", parent -> data);
    if(parent -> right) write_tree_in_file(parent -> right, output);
    fprintf(output, ")");
    return;
}

void write_tree_in_file_pre(struct tree_node_t* parent, FILE* output) {
    fprintf(output, "(%d", parent -> data);
    if(parent ->  left) write_tree_in_file_pre(parent ->  left, output);
    if(parent -> right) write_tree_in_file_pre(parent -> right, output);
    fprintf(output, ")");
    return;
}

void write_tree_in_file_post(struct tree_node_t* parent, FILE* output) {
    fprintf(output, "(");
    if(parent ->  left) write_tree_in_file_post(parent ->  left, output);
    if(parent -> right) write_tree_in_file_post(parent -> right, output);
    fprintf(output, "%d)", parent -> data);
    return;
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

void end(struct tree_node_t* parent, char* ts, FILE* Dump_file) {
    free_tree(parent);
    free(ts);
    fclose(Dump_file);
}

void free_tree(struct tree_node_t* node) {
    if(node -> left  != NULL) free_tree(node ->  left);
    if(node -> right != NULL) free_tree(node -> right);

    node = {}; // зануление всех полей
    free(node);

    return;
}

void print_node(struct tree_node_t* node) {
    printf("Node: self %p, parent %p, data %d, left %p, right %p\n\n", node, node -> parent, node -> data, node -> left, node -> right);
    return;
}