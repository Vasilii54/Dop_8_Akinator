#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <time.h>

void write_tree(FILE* list, struct tree_node_t* data);
void write_node(FILE* list, struct tree_node_t* data);
void write_sons(FILE* list, struct tree_node_t* data);
void write_node_first(FILE* list, struct tree_node_t* data);

char* get_time();
void make_folder(char* ts);
FILE* get_dump_file(char* ts);
void add_picture(char* ts, struct tree_node_t* data, FILE* Dump_file, const char* head);

#define HEADER_FONT_SIZE 70
#define TITLE_FONT_SIZE 35

void add_picture(char* ts, struct tree_node_t* data, FILE* Dump_file, const char* head) {
    static int counter = 0;
    counter++;

    char name[] = "list.dot";
    FILE* list = fopen(name, "w");

    write_node_first(list, data); // открываем файл и записываем первую вершину.

    write_tree(list, data -> left); // пишем в файл левое и правое поддеревья
    write_tree(list, data -> right); 

    fprintf(list, "}\n"); // завершение файла с описанием дерева, закрытие файла.
    fclose(list);

    char* buff = (char*)calloc(300, 1);

    // sprintf(buff, "dot -Tpng %s -o output_%s_%d.png && move ./output_%s_%d.png ./Dumps/Dump_%s/output_%s_%d.png >nul && del %s", 
    //                        name,     ts, counter,                   ts, counter,           ts,        ts, counter,        name);
    
    // вариант ниже не удаляет list.dot, нужен для отладки

    sprintf(buff, "dot -Tpng %s -o output_%s_%d.png && move ./output_%s_%d.png ./Dumps/Dump_%s/output_%s_%d.png >nul", 
                        name,     ts, counter,                   ts, counter,           ts,        ts, counter);
    
    // printf("<%s>\n", buff);
    system(buff);
    fprintf(Dump_file, "<p style=\"font-size: %dpx;\">%s</p>", TITLE_FONT_SIZE, head);
    fprintf(Dump_file, "<img src = \"output_%s_%d.png\">\n\n<hr>\n\n", ts, counter);
    return;
}

void write_tree(FILE* list, struct tree_node_t* root) {
    // рекурсивные вызовы
    if(root) {
        write_node(list, root);
        if(root -> left)  write_tree(list, root -> left);
        if(root -> right) write_tree(list, root -> right);
    }
    return;
}

void write_node_first(FILE* list, struct tree_node_t* data) {
    fprintf(list, "// Auto generated code\n"); // запись параметров графа в файл
    fprintf(list, "digraph G{\n");  

    // fprintf(list, "size=\"6.7,15\";\n"); // позволяет задать ширину картинке. Может быть полезно для печати, но урезает качество
    
    fprintf(list, "rankdir=TB;\n"); // задаёт ориенацию графа сверху вних, LR - слева направо
    fprintf(list, "node[color=\"red\",fontsize=14];\n"); // задаёт вид вершин по умолчанию
    fprintf(list, "edge[color=\"darkgreen\",fontcolor=\"blue\",fontsize=12];\n\n"); // задаёт вид рёбер по умолчанию
    
    // нулевая вершина особенная, служебная. Покрасим её иначе:
    fprintf(list, "node_%p [shape=Mrecord, color=\"#ccd30b\", label=\"<parent> parent %p | <self> self %p | <data> data %d | <left> left %p | <right> right %p\"];\n", data -> self, data -> parent, data -> self, data -> data, data -> left, data -> right);
 
    // write_sons(list, data);

    write_node(list, data);
}

void write_sons(FILE* list, struct tree_node_t* data) {
    // static int counter_of_node = 1;
    // counter_of_node++; // первая вершина уже нарисована
    char color[8] = "#12bf29";

    if(data -> left) {
        struct tree_node_t* left = data -> left; 
        fprintf(list, "node_%p [shape=Mrecord, color = \"%s\", label=\"<parent> parent %p | <self> self %p | <data> data %d | <left> left %p | <right> right %p\"];\n", left -> self, color, left -> parent, left -> self, left -> data, left -> left, left -> right);
    }
    
    if(data -> right) {
        struct tree_node_t* right = data -> right;
        fprintf(list, "node_%p [shape=Mrecord, color = \"%s\", label=\"<parent> parent %p | <self> self %p | <data> data %d | <left> left %p | <right> right %p\"];\n", right -> self, color, right -> parent, right -> self, right -> data, right -> left, right -> right);
    }
}

void write_node(FILE* list, struct tree_node_t* data) { // ПЕРЕДЕЛАТЬ ДЛЯ ДЕРЕВА
    
    write_sons(list, data);
    // смотри функцию write_list в папке со списком для референсов. TODO: уровни дерева, и проч. и проч.

    if(data -> parent) fprintf(list, "node_%p:<parent> -> node_%p:<self>;\n", data -> self, data -> parent -> self); // data -> self

    if(data -> left) fprintf(list, "node_%p:<left> -> node_%p:<self>;\n", data -> self, data -> left -> self);

    if(data -> right) fprintf(list, "node_%p:<right> -> node_%p:<self>;\n", data -> self, data -> right -> self);


    // if(data -> parent) fprintf(list, "node_%p -> node_%p;\n", &data, data -> parent); // data -> self
    // if(data -> left) fprintf(list, "node_%p -> node_%p;\n", &data, data -> left);
    // if(data -> right) fprintf(list, "node_%p -> node_%p;\n", &data, data -> right);
    
    
    return;
}

char* get_time() {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    char* ts = (char*)calloc(64, 1);
    assert(ts != NULL);
    strftime(ts, 64, "%Y-%m-%d_%H-%M-%S", tm);
    return ts;
}

void make_folder(char* ts) {
    char* first_buff = (char*)calloc(150, 1);
    assert(first_buff != NULL);
    sprintf(first_buff, "mkdir \"C:/Users/erm-v/Documents/Programming_meow"
        "/First_semester/DOPY_DEDA/Dop_8_Tree/Dumps/Dump_%s\"", ts);
    system(first_buff);
    free(first_buff);
}

FILE* get_dump_file(char* ts) {
    char* relative_path = (char*)calloc(150, 1);
    assert(relative_path != NULL);
    sprintf(relative_path, "./Dumps/Dump_%s/Dump_%s.html", ts, ts);
    FILE* Dump_file = fopen(relative_path, "w");
    

    // fprintf(Dump_file, "<pre>\nГРАФИЧЕСКИЙ ДАМП ДВУСВЯЗНОГО СПИСКА\n");
    fprintf(Dump_file, "<pre>\n<p style=\"font-size: %dpx;\">ГРАФИЧЕСКИЙ ДАМП ДЕРЕВА</p>\n", HEADER_FONT_SIZE);

    free(relative_path);
    return Dump_file;
}

