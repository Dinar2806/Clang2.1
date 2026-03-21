

// Определение типа для дерева
typedef struct node node;
typedef node* tree;

// Структура узла дерева
struct node 
{
    int val;
    tree l;
    tree r;
};

// Создание пустого дерева
tree empty_tree(void);

// Построение нового узла дерева
tree build_tree(int val, tree l, tree r);

// Уничтожение дерева (освобождение памяти)
void destroy(tree t);

// Получение левого поддерева
tree left(tree t);

// Получение правого поддерева
tree right(tree t);

// Получение значения в корне дерева
int value(tree t);

// Проверка, пустое ли дерево
int is_empty(tree t);

// Вставка значения в дерево
tree insert(tree t, int val);

// Поиск минимального элемента в правом поддереве
tree find_min_in_right(tree t);

// Удаление значения из дерева
tree delete_node(tree t, int val);

// Печать дерева
void print_tree(tree t, int depth);

// Обход дерева
void _traversal(tree root);

// Вывод узла дерева
void _print_node(tree node, int depth);
