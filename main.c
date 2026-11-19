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

#define LEN_TREE 30
#define MX_READ 5000

#define ANCHOR printf("This is line %d\n", __LINE__);

struct tree_node_t {
    MY_TYPE data[30];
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
void game(const char* path);
void play(struct tree_node_t* root);
char get_answer();
void readline(char* dst, size_t dst_size);

// TODO: запись дерева в файл в префиксной и других формах, чтение из этого файла.

int main() {

    game("akinator_data.txt");

    return 0;
}
// (zhivotnoe(Cherepaha(Murlika)(Poltorashka))(physik(seminarist(Tairova)(Ovchinkin))(President of Russia(Putin)(Kakoy-to chelovek))))

// (Eto zhivotnoe?(Poltorashka)(Kakoy-to chelovek))
void game(const char* path) {
    char* ts = get_time();
    FILE* Dump_file = get_dump_file(ts);

    struct tree_node_t* data = get_tree_from_file(path, PREFIX_NOTATION);

    add_picture(ts, data, Dump_file, "Считанные данные акинатора в удобном виде", QUICK_VIEW);

    add_picture(ts, data, Dump_file, "Считанные данные акинатора в расширенном виде", FULL_VIEW); 

    // приветственные слова
    printf("Hello, I am Akinator!\nLets start a game with me:\n"
           "Think of a real or fictional character. I will try to guess it.\n");
    
    play(data);

    add_picture(ts, data, Dump_file, "Данные акинатора после игры", QUICK_VIEW); 

    write_tree_into_file(path, data, PREFIX_NOTATION);

    end(ts, Dump_file, data);
    return;
}

void play(struct tree_node_t* root) {
    // обработка дерева с одним сыном
    if((root -> left && !(root -> right)) || (root -> right && !(root -> left))) { printf("Неверный случай! Дерево с одним поддеревом\n"); return; }

    if(root -> left && root -> right) {
        printf("Eto %s? [y/n]\n", root -> data);
        // while(scanf(" %c", &answer) != 1 || (answer != 'y' && answer != 'n')) printf("Wrong input!\n");
        
        char answer = get_answer();

        if(answer == 'y') play(root -> left);
        else if(answer == 'n') play(root -> right);
        else printf("Ошибка в программе, пользователь ввёл неправильный символ <%d> но это не было обработано\n", answer);
    }
    else if(!root -> left && !root -> right) {
        printf("Eto %s!\nAm I right? [y/n]\n", root -> data);

        char answer = get_answer();

        if(answer == 'y') { 
            printf("Of course! :) I always make a correct answer. Thank you for playing!\n"); 
            return; 
        }
        else if(answer == 'n') { // потом добавить обработку неправильного ввода
            printf("Oh now! I lost! I am so sad...\nPlease, enter the character that you guessed:\n");
            char character[30] = {};
            int r = 0;

            readline(character, 29);

            printf("Please, enter: the difference between %s and %s is that %s is...\n", root->data, character, character);
            char difference[30] = {};
            
            readline(difference, 29);

            MY_TYPE tmp[30] = {};
            strcpy(tmp, root -> data);

            strcpy(root -> data, difference);

            init_node(root, character, LEFT_NODE);
            init_node(root, tmp, RIGHT_NODE);

            printf("Thank you for this game!\n");
            return;
        }
        else { printf("you cant be here\n"); return; }
    }
    else {
        printf("Ошибка в программе, попали в непонятно какой узел\n");
        return;
    }
}


// Читает одну непустую строку, обрезает пробелы по краям,
// кладёт в dst (не длиннее dst_size - 1 символов).
void readline(char* dst, size_t dst_size) {
    for (;;) {
        char buf[256];
        if (!fgets(buf, sizeof buf, stdin)) {
            return; // EOF / ошибка
        }

        // если строка не влезла — дочитываем остаток, чтобы не мусорить в буфере
        if (!strchr(buf, '\n')) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Слишком длинный ввод, попробуйте ещё раз.\n");
            continue;
        }

        // обрезаем пробелы с обоих концов
        char *s = buf;
        while (isspace((unsigned char)*s)) s++;
        char *e = s + strlen(s);
        while (e > s && isspace((unsigned char)e[-1])) e--;
        *e = '\0';

        if (*s == '\0') {
            printf("Пустой ввод, попробуйте ещё раз.\n");
            continue;
        }

        if ((size_t)(e - s) >= dst_size) {
            printf("Слишком длинно (максимум %zu символов), попробуйте ещё раз.\n",
                   dst_size - 1);
            continue;
        }

        memcpy(dst, s, (size_t)(e - s));
        dst[e - s] = '\0';
        return;
    }
}

char get_answer() {
    char answer = '\0';
    for (;;) {
        int r = scanf(" %c", &answer);
        if (r == EOF) { printf("\nget EOF, work is ower\n"); return '\0'; }
        // убираем остаток строки
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}

        if (answer == 'y' || answer == 'n') return answer;
        printf("Wrong input! Make it again, please.\n");
    }
}

struct tree_node_t* get_tree_from_file(const char* path, int mode) {
    FILE* input_pre = fopen(path, "r");

    ssize_t size = get_file_size(path);

    char* buffer = (char*)calloc(size + 1, sizeof(char));
    assert(buffer);
    fread(buffer, 1, size, input_pre);
    buffer[size] = '\0';
    fclose(input_pre);

    // int num_of_nodes = get_num_of_nodes(buffer, size);

    // struct tree_node_t** tree = (struct tree_node_t**)calloc(num_of_nodes, sizeof(struct tree_node_t*));
    // assert(tree);

    int pos = 0;
    int flag = 0;

    // printf("In reading function buffer is: <%s>\n\n", buffer);

    struct tree_node_t* root = NULL;

    switch(mode) {
        case PREFIX_NOTATION:  flag = read_tree_pre(buffer, &pos, &root, NULL, ROOT_NODE); break;

        // ниже возможность читать дерево в постфиксной и инфиксной нотациях, но ещё не сделал функции для этого

        // case POSTFIX_NOTATION: flag = read_tree_post(buffer, &pos, tree, &idx, NULL, ROOT_NODE); break;
        // case INFIX_NOTATION:   flag = read_tree     (buffer, &pos, tree, &idx, NULL, ROOT_NODE); break;

        default: printf("strange mode of notation: %d in reading tree from file, function get_tree_from_file, path is %s\n", mode, path); break;
    }

    if(flag < 0) printf("some error in reading\n");
    
    free(buffer);
    return root;
}

int read_tree_pre(const char* buffer, int* pos,
                  struct tree_node_t** node,
                  struct tree_node_t* parent, int side) {

    if (buffer[*pos] != '(') {
        printf("In function read_tree_pre in line %d pos = %d, buffer[*pos] == %c, but not '(' char\n", __LINE__, *pos, buffer[*pos]);           
        return -1;   // ожидаем '('
    }
    (*pos)++;                             // пропускаем '('

    char data[30] = {};
    size_t i = 0;
    while (buffer[*pos] != ')' && buffer[*pos] != '(' && buffer[*pos] != '\0') { //  TODO: считывание строк
        data[i++] = buffer[(*pos)++];
    }
    data[i] = '\0';

    if(i == 0) { printf("Empty string in reading function!"); return -1; }
    
    // if (neg) data = -data;

    /* --- создаём узел и кладём в массив --- */
    *node = init_node(parent, data, side);

    if (!node) { printf("Error of node initialisation\n"); return -1; }
    
    // arr[(*idx)++] = node; // рудимент

    // левый потомок, если он есть
    if (buffer[*pos] == '(') {
        if (read_tree_pre(buffer, pos, &((*node) -> left), *node, LEFT_NODE) < 0)
            return -1;
    }

    // правый потомок, если он есть
    if (buffer[*pos] == '(') {
        if (read_tree_pre(buffer, pos, &((*node) -> right), *node, RIGHT_NODE) < 0)
            return -1;
    }

    // закрывающая скобка
    if (buffer[*pos] != ')') {
        printf("Error - function is ower not on ')' char\n"
               "buffer is: %s\n"
               "buffer[*pos] = <%c>, data = %d, node = %p, parent = %p, side = %d, pos = %d\n",
                buffer, buffer[*pos],  data,  (*node) -> self, parent -> self, side, *pos); 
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
    fprintf(output, "%s", parent -> data);
    if(parent -> right) write_tree_in_file(parent -> right, output);
    fprintf(output, ")");
    return;
}

void write_tree_in_file_pre(struct tree_node_t* parent, FILE* output) {
    fprintf(output, "(%s", parent -> data);
    if(parent ->  left) write_tree_in_file_pre(parent ->  left, output);
    if(parent -> right) write_tree_in_file_pre(parent -> right, output);
    fprintf(output, ")");
    return;
}

void write_tree_in_file_post(struct tree_node_t* parent, FILE* output) {
    fprintf(output, "(");
    if(parent ->  left) write_tree_in_file_post(parent ->  left, output);
    if(parent -> right) write_tree_in_file_post(parent -> right, output);
    fprintf(output, "%s)", parent -> data);
    return;
}

// функции для работы с деревом

struct tree_node_t* init_node(struct tree_node_t* parent, MY_TYPE* data, uint8_t side) {
    struct tree_node_t* node = (struct tree_node_t*)calloc(1, sizeof(struct tree_node_t));
    assert(node);

    node -> parent = parent;
    strcpy(node -> data, data);
    node -> self = node;

    if(side == 0)      parent -> left  = node;
    else if(side == 1) parent -> right = node;
    else if(side != 2) { // обработка некорректного значения side 
        printf("Your side is not correct! 2 is root, 0 is left and 1 is right"
               "but you gave init_node funcion side: %d. Node %p  with data %s and parent %p has been deleted, function returned NULL\n",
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