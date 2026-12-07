#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdint.h>
#include <assert.h>
#include <stdarg.h>

#include <windows.h>
#include <locale.h>

typedef char MY_TYPE;

enum some_constants {
    LEFT_NODE,
    RIGHT_NODE,
    ROOT_NODE,
    PREFIX_NOTATION,
    POSTFIX_NOTATION,
    INFIX_NOTATION,
    FULL_VIEW,
    QUICK_VIEW
};

#define LEN_DATA 100
#define MX_READ 5000
#define NUM_OF_NODES 200
#define DEPTH_OF_TREE 30

#define BOTH_KIDS(x) ((x->left) && (x->right))
#define NO_KIDS(x) (!(x->left) && !(x->right))

#define ANCHOR printf("This is line %d\n", __LINE__);

struct tree_node_t {
    MY_TYPE data[LEN_DATA];
    struct tree_node_t* self;
    struct tree_node_t* left;
    struct tree_node_t* right;
    struct tree_node_t* parent;
};

void end(char* ts, FILE* Dump_file, ...);
void print_node(struct tree_node_t* node);
void free_tree(struct tree_node_t* node);

ssize_t get_file_size(const char *path);

struct tree_node_t* init_node(struct tree_node_t* parent, MY_TYPE* data, uint8_t side); // side записаны в enum

void write_tree_into_file(const char* path, struct tree_node_t* parent, int mode);

void write_tree_in_file     (struct tree_node_t* parent, FILE* output);
void write_tree_in_file_pre (struct tree_node_t* parent, FILE* output);
void write_tree_in_file_post(struct tree_node_t* parent, FILE* output);

int get_num_of_nodes(char* buffer, ssize_t size);
int read_tree_pre(const char* buffer, int* pos,
                  struct tree_node_t** node,
                  struct tree_node_t* parent, int side);

struct tree_node_t* get_tree_from_file(const char* path, int mode); // ЧИТАЛКА

// Функции для игры в акинатора
void game_on_tree(const char* path);
void game(struct tree_node_t* data);
void play(struct tree_node_t* root);
char get_answer();
int get_num(int floor, int ceil);
void readline(char* dst, size_t dst_size);
void do_language();
int yes_or_no();

void gamemode_two(struct tree_node_t* data);
void gamemode_three(struct tree_node_t* data);
void fill_names(struct tree_node_t* data, char names[NUM_OF_NODES][LEN_DATA], int* pos);

void find_node(struct tree_node_t *data, const char name[], char (*list)[LEN_DATA], int mode);
void print_path(struct tree_node_t *node, int *idx, char (*list)[LEN_DATA], int mode); // от mode зависит нужна ли печать пути во время исполнения

int my_strlen(char str[LEN_DATA]);