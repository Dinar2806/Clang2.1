#ifndef TREE_UTILS_H
#define TREE_UTILS_H

#include "structs.h"

/**
 * Находит и выводит значения всех листьев дерева, 
 * находящихся на минимальной глубине (ближайших к корню).
 * Использует алгоритм обхода в ширину (BFS) с двумя очередями.
 *
 * @param t Корень исследуемого дерева
 */
void get_leaf(tree t);

#endif // TREE_UTILS_H
