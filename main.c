#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdint.h>
#include <assert.h>
#include <stdarg.h>

typedef int MY_TYPE;

enum some_constants {
    LEFT_NODE,
    RIGHT_NODE,
    ROOT_NODE,
    PREFIX_NOTATION,
    POSTFIX_NOTATION,
    INFIX_NOTATION
};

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

void end(char* ts, FILE* Dump_file, ...);
void print_node(struct tree_node_t* node);
void free_tree(struct tree_node_t* node);

ssize_t get_file_size(const char *path);

struct tree_node_t* init_root(MY_TYPE data);
struct tree_node_t* init_node(struct tree_node_t* parent, MY_TYPE data, uint8_t side); // side записаны в enum

void write_tree_into_file(const char* path, struct tree_node_t* parent, int mode);

void write_tree_in_file     (struct tree_node_t* parent, FILE* output);
void write_tree_in_file_pre (struct tree_node_t* parent, FILE* output);
void write_tree_in_file_post(struct tree_node_t* parent, FILE* output);

int get_num_of_nodes(char* buffer, ssize_t size);
int read_tree_pre(const char* buffer, int* pos,
                  struct tree_node_t** arr, int* idx,
                  struct tree_node_t* parent, int side);

struct tree_node_t** get_tree_from_file(const char* path, int mode); // ЧИТАЛКА

// TODO: запись дерева в файл в префиксной и других формах, чтение из этого файла.

int main() {
    char* ts = get_time();
    FILE* Dump_file = get_dump_file(ts);

    // создадим пробное дерево вручную
    struct tree_node_t* parent = init_node(NULL, 52, ROOT_NODE);
    add_picture(ts, parent, Dump_file, "Родитель");
    struct tree_node_t* left = init_node(parent, 42, LEFT_NODE);
    struct tree_node_t* right = init_node(parent, 67, RIGHT_NODE);
    add_picture(ts, parent, Dump_file, "Приклеил");
    struct tree_node_t* leftleft = init_node(left, 34, LEFT_NODE);
    add_picture(ts, parent, Dump_file, "Приклеил ещё");

    write_tree_into_file("tree1_pre.txt", parent, PREFIX_NOTATION); 
    // также можно записать в постфиксной и инфиксной нотациях, но пока что читалка только из префиксной

    struct tree_node_t** tree1 = get_tree_from_file("tree1_pre.txt", PREFIX_NOTATION);

    add_picture(ts, tree1[0], Dump_file, "Прочитал из файла: ЖЖЖЖЖЖ");
   
    // создадим ещё одно дерево - побольше
    struct tree_node_t* tree[LEN_TREE] = {};
    tree[0] = init_node(NULL, 1, ROOT_NODE);
    for(int i = 1; i < 21; ++i) {
        tree[i] = init_node(tree[i / 2], i, i % 2);
        // add_picture(ts, tree[0], Dump_file, "");
    }
    add_picture(ts, tree[0], Dump_file, "Большое созданное дерево");

    write_tree_into_file("big_tree_pre.txt", tree[0], PREFIX_NOTATION);

    struct tree_node_t** big_tree = get_tree_from_file("big_tree_pre.txt", PREFIX_NOTATION);

    add_picture(ts, big_tree[0], Dump_file, "Прочитал большое дерево из файла");

    end(ts, Dump_file, parent, tree[0], tree1[0], big_tree[0]); 
    return 0;
}

struct tree_node_t** get_tree_from_file(const char* path, int mode) {
    FILE* input_pre = fopen(path, "r");

    ssize_t size = get_file_size(path);

    char* buffer = (char*)calloc(size + 1, sizeof(char));
    assert(buffer);
    fread(buffer, 1, size, input_pre);
    buffer[size] = '\0';
    fclose(input_pre);

    int num_of_nodes = get_num_of_nodes(buffer, size);
    
    struct tree_node_t** tree = (struct tree_node_t**)calloc(num_of_nodes, sizeof(struct tree_node_t*));
    assert(tree);

    int pos = 0;
    int idx = 0;

    int flag = 0;

    // printf("In reading function buffer is: <%s>\n\n", buffer);

    switch(mode) {
        case PREFIX_NOTATION:  flag = read_tree_pre (buffer, &pos, tree, &idx, NULL, ROOT_NODE); break;

        // ниже возможность читать дерево в постфиксной и инфиксной нотациях, но ещё не сделал функции для этого

        // case POSTFIX_NOTATION: flag = read_tree_post(buffer, &pos, tree, &idx, NULL, ROOT_NODE); break;
        // case INFIX_NOTATION:   flag = read_tree     (buffer, &pos, tree, &idx, NULL, ROOT_NODE); break;

        default: printf("strange mode of notation: %d in reading tree from file, function get_tree_from_file, path is %s\n", mode, path); break;
    }

    if(flag < 0) printf("some error in reading\n");
    
    free(buffer);
    return tree;
}

int read_tree_pre(const char* buffer, int* pos,
                  struct tree_node_t** arr, int* idx,
                  struct tree_node_t* parent, int side) {

    if (buffer[*pos] != '(') {
        printf("In function read_tree_pre in line %d pos = %d, buffer[*pos] == %c, but not '(' char\n", __LINE__, *pos, buffer[*pos]);           
        return -1;   // ожидаем '('
    }
    (*pos)++;                             // пропускаем '('

    // читаем число (с учётом знака)
    int data = 0, neg = 0;

    if (buffer[*pos] == '-') { 
        neg = 1; 
        (*pos)++; 
    }

    if (buffer[*pos] < '0' || buffer[*pos] > '9') { // если не число внутри скобок
        printf("There is not a number inside staples (skobochki)\n");
        return -1;
    }
    while (buffer[*pos] >= '0' && buffer[*pos] <= '9') {
        data = data * 10 + (buffer[*pos] - '0');
        (*pos)++;
    }
    
    if (neg) data = -data;

    /* --- создаём узел и кладём в массив --- */
    struct tree_node_t* node = init_node(parent, data, side);

    if (!node) { printf("Error of node initialisation\n"); return -1; }
    
    arr[(*idx)++] = node;

    // левый потомок, если он есть
    if (buffer[*pos] == '(') {
        if (read_tree_pre(buffer, pos, arr, idx, node, LEFT_NODE) < 0)
            return -1;
    }

    // правый потомок, если он есть
    if (buffer[*pos] == '(') {
        if (read_tree_pre(buffer, pos, arr, idx, node, RIGHT_NODE) < 0)
            return -1;
    }

    // закрывающая скобка
    if (buffer[*pos] != ')') {
        printf("Error - function is ower not on ')' char\n"
               "buffer is: %s\n"
               "buffer[*pos] = <%c>, data = %d, node = %p, parent = %p, side = %d, pos = %d, idx = %d\n",
                buffer,     buffer[*pos],  data,node -> self, parent -> self, side,     *pos,     *idx ); 
        return -1;
    }
    
    (*pos)++;
    return 0;
}

int get_num_of_nodes(char* buffer, ssize_t size) {
    int cnt = 0;
    for(int i = 0; i < size+1; ++i) {
        if(buffer[i] == ')') cnt++;
    }
    return cnt;
}

// функции для записи дерева в файл разными нотациями

void write_tree_into_file(const char* path, struct tree_node_t* parent, int mode) {
    FILE* to_write_in = fopen(path, "w");

    switch(mode) {
        case PREFIX_NOTATION:  write_tree_in_file_pre (parent, to_write_in); break;
        case POSTFIX_NOTATION: write_tree_in_file_post(parent, to_write_in); break;
        case INFIX_NOTATION:   write_tree_in_file     (parent, to_write_in); break;

        default: printf("strange mode of notation: %d in function write_tree_to_file, path is %s\n", mode, path); break;
    }

    fclose(to_write_in);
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

// функции для работы с деревом

struct tree_node_t* init_node(struct tree_node_t* parent, MY_TYPE data, uint8_t side) {
    struct tree_node_t* node = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    assert(node);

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

void end(char* ts, FILE* Dump_file, ...) {
    free(ts);
    fclose(Dump_file);

    va_list parents;
    va_start(parents, Dump_file);

    struct tree_node_t* parent = NULL;
    do {
        va_arg(parents, struct tree_node_t*);
        free_tree(parent);
    } while(parent != NULL);

    va_end(parents);
    return;
}

void free_tree(struct tree_node_t* node) {
    if(!node) return;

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