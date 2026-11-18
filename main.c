#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdint.h>
#include <assert.h>

typedef int MY_TYPE;

#define ROOT_NODE  2
#define LEFT_NODE  0
#define RIGHT_NODE 1

#define LEN_TREE 30
#define MX_READ 5000

#define ANCHOR printf("This is line %d\n", __LINE__);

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

ssize_t get_file_size(const char *path);
int get_num_of_nodes(const char *path, FILE* output);
// int read_tree_pre(int start, int size, char* buffer, const char *path, struct tree_node_t* tree, FILE* output_pre, struct tree_node_t* parent, int side);
int read_tree_pre(const char* buffer, int* pos,
                  struct tree_node_t** arr, int* idx,
                  struct tree_node_t* parent, int side);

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

    // FILE* output_post = fopen("./tree1_post.txt", "w");
    // write_tree_in_file_post(parent, output_post);
    // fclose(output_post);

    // FILE* output = fopen("./tree1.txt", "w");
    // write_tree_in_file(parent, output);
    // fclose(output);

    output_pre = fopen("tree1_pre.txt", "r");
    // без get_num_of_nodes тк читает весь файл и позиция оказывается в конце файла
    // int num_of_nodes = get_num_of_nodes("tree1_pre.txt", output_pre);

    int size = get_file_size("tree1_pre.txt");
    char* buffer = (char*)calloc(size + 1, sizeof(char));
    assert(buffer);
    fread(buffer, 1, size, output_pre);
    buffer[size] = '\0';
    fclose(output_pre);

    // считаем количество узлов по (
    int num_of_nodes = 0;
    for (int i = 0; i < size; ++i)
        if (buffer[i] == '(') num_of_nodes++;


    struct tree_node_t** tree1 = (struct tree_node_t**)calloc(num_of_nodes, sizeof(struct tree_node_t*));
    // for(int i = 0; i < num_of_nodes; ++i) { // функция чтения из файла сама создаёт в памяти место под node
    //     tree1[i] = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    // }

    // printf("num of nodes is %d\n", get_num_of_nodes("tree1_pre.txt", output_pre));

    // printf("size of file is: %d\n", size);
    // ANCHOR
    // read_tree_pre(0, size, buffer, "tree1_pre.txt", tree1, output_pre, NULL, ROOT_NODE);
    int pos = 0;
    int idx = 0;
    if( read_tree_pre(buffer, &pos,
                  tree1, &idx,
                  NULL, ROOT_NODE) < 0) printf("some error\n");
    
    free(buffer);

    // ANCHOR
    fclose(output_pre);
    add_picture(ts, tree1[0], Dump_file, "Прочитал из файла: Ж");
    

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

    // Теперь попробуем считать это дерево !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

    FILE* output_pre2 = fopen("tree2_pre.txt", "r");
    // без get_num_of_nodes тк читает весь файл и позиция оказывается в конце файла
    // int num_of_nodes = get_num_of_nodes("tree1_pre.txt", output_pre);

    int size2 = get_file_size("tree2_pre.txt");
    char* buffer2 = (char*)calloc(size2 + 1, sizeof(char));
    assert(buffer2);
    fread(buffer2, 1, size2, output_pre2);
    buffer2[size2] = '\0';
    fclose(output_pre2);

    // считаем количество узлов по (
    int num_of_nodes2 = 0;
    for (int i = 0; i < size2; ++i)
        if (buffer2[i] == '(') num_of_nodes2++;


    struct tree_node_t** tree2 = (struct tree_node_t**)calloc(num_of_nodes2, sizeof(struct tree_node_t*));
    // for(int i = 0; i < num_of_nodes; ++i) { // функция чтения из файла сама создаёт в памяти место под node
    //     tree1[i] = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    // }

    // printf("num of nodes is %d\n", get_num_of_nodes("tree1_pre.txt", output_pre));

    // printf("size of file is: %d\n", size);
    // ANCHOR
    // read_tree_pre(0, size, buffer, "tree1_pre.txt", tree1, output_pre, NULL, ROOT_NODE);
    int pos2 = 0;
    int idx2 = 0;
    if( read_tree_pre(buffer2, &pos2,
                  tree2, &idx2,
                  NULL, ROOT_NODE) < 0) printf("some error\n");
    
    free(buffer2);

    // ANCHOR
    fclose(output_pre2);
    add_picture(ts, tree2[0], Dump_file, "Прочитал из файла ВО ВТОРОЙ РАЗ: Ж");
    
    // !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

    // FILE* output2 = fopen("./tree2.txt", "w");
    // write_tree_in_file(tree[0], output2);
    // fclose(output2);
    free_tree(tree1[0]);
    free_tree(tree2[0]);
    free_tree(tree[0]);
    end(parent, ts, Dump_file); 
    return 0;
}

int read_tree_pre(const char* buffer, int* pos,
                  struct tree_node_t** arr, int* idx,
                  struct tree_node_t* parent, int side) {

    if (buffer[*pos] != '(') return -1;   // ожидаем '('
    (*pos)++;                              // пропускаем '('

    /* --- читаем число (с учётом знака) --- */
    int data = 0, neg = 0;
    if (buffer[*pos] == '-') { neg = 1; (*pos)++; }
    if (buffer[*pos] < '0' || buffer[*pos] > '9') return -1;
    while (buffer[*pos] >= '0' && buffer[*pos] <= '9') {
        data = data * 10 + (buffer[*pos] - '0');
        (*pos)++;
    }
    if (neg) data = -data;

    /* --- создаём узел и кладём в массив --- */
    struct tree_node_t* node = init_node(parent, data, side);
    if (!node) return -1;
    arr[(*idx)++] = node;

    /* --- левый потомок, если он есть --- */
    if (buffer[*pos] == '(') {
        if (read_tree_pre(buffer, pos, arr, idx, node, LEFT_NODE) < 0)
            return -1;
    }

    /* --- правый потомок, если он есть --- */
    if (buffer[*pos] == '(') {
        if (read_tree_pre(buffer, pos, arr, idx, node, RIGHT_NODE) < 0)
            return -1;
    }

    /* --- закрывающая скобка --- */
    if (buffer[*pos] != ')') return -1;
    (*pos)++;
    return 0;
}

/*
int read_tree_pre(int start, int size, char* buffer, const char *path, struct tree_node_t* tree, FILE* output_pre, struct tree_node_t* parent, int side) {

    for(int i = start; i < size; ++i) {
        if(buffer[i] == '(') {
            int data = 0;
            sscanf((buffer+i+1), "%d", &data);
            tree = init_node(parent, data, side);
            tree++;
            int st2 = read_tree_pre(i + 1, size, buffer, path, tree, output_pre, tree - 1, LEFT_NODE);
            read_tree_pre(st2 + 1, size, buffer, path, tree, output_pre, tree - 2, RIGHT_NODE);
        }
        if(buffer[i] == ')') {
            return i;
        }
    }
    return 0;
}*/

int get_num_of_nodes(const char *path, FILE* output) {
    int size = get_file_size(path);
    // printf("size of file is: %d\n", size);
    char* buffer = (char*)calloc(size+1, sizeof(char));
    assert(buffer != NULL);

    fgets(buffer, MX_READ, output);
    // buffer[m] = '\0'; // ?!
    // printf("buffer is: %s\n", buffer);

    int cnt = 0;
    for(int i = 0; i < size+1; ++i) {
        if(buffer[i] == ')') cnt++;
    }
    free(buffer);
    // printf("cnt is: %d\n", cnt);
    return cnt;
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

ssize_t get_file_size(const char *path) {
    struct stat st;
    if(stat(path, &st) == -1) { // возвращает -1 если файл не найден
        printf("file by path: %s didnt found\n", path);
        perror("stat"); // выводит сообщение
        return -1;
    }

    return (ssize_t)st.st_size; // приведение типа тк по умолчанию тип off_t
}