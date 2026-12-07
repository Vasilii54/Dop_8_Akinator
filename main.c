#include "./code/header.h"
#include "./code/graphical_dump.c"
#include "./code/game.c"
#include "./code/reading_writing.c"

/*
    DONE:
        запись дерева в файл в префиксной и других формах, чтение из этого файла.
        добавить возможность смотреть определение объекта, видеть разницу и сходство между А и Б
        СДЕЛАТЬ ЗАПИСЬ ПУТИ В СПИСОК, ЗАТЕМ СРАВНИВАТЬ ПУТИ В ТРЕТЬЕМ РЕЖИМЕ И ВЫВОДИТЬ ПОХОЖЕСТЬ/ РАЗНОСТЬ
    TODO:
        окошко с игрой (raylib или txwindow)
*/

int main() {
    do_language();

    game_on_tree("./data/akinator_data.txt"); // HARDCode
    return 0;
}