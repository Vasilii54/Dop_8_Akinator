#include "main.c"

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