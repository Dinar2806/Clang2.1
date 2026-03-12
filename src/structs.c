
#include <stdio.h>
#include <stdlib.h>




typedef struct node node;

typedef node* tree;

struct node 
{
    int val;
    tree l;
    tree r;

};


tree empty_tree()
{
    return NULL;
}

tree build_tree(int val, tree l, tree r)
{
    tree new = malloc(sizeof(node));
    if (new == NULL)
    {
        return NULL;
    }
    new->val = val;
    new->l = l;
    new->r = r;

    return new;


}

void destroy(tree t)
{
    if (t != NULL)
    {
        destroy(t->l);
        destroy(t->r);
        free(t);
    }
}

tree left(tree t)
{
    return t->l;
}

tree right(tree t)
{
    return t->r;
}

int value(tree t)
{
    return t->val;
}

int is_empty(tree t)
{
    return t == NULL;
}



tree insert(tree t, int val)
{
    // Создаем новый узел
    tree new_node = build_tree(val, empty_tree(), empty_tree());
    if (new_node == NULL) return t;
    
    // Если дерево пустое, новый узел становится корнем
    if (is_empty(t))
    {
        return new_node;
    }
    
    tree current = t;
    tree parent = NULL;
    
    // Ищем место для вставки
    while (current != NULL)
    {
        parent = current;
        
        if (val < current->val)
        {
            current = current->l;
        }
        else if (val > current->val)
        {
            current = current->r;
        }
        else
        {
            // Значение уже существует, удаляем новый узел и возвращаем дерево
            free(new_node);
            return t;
        }
    }
    
    // Вставляем новый узел
    if (val < parent->val)
    {
        parent->l = new_node;
    }
    else
    {
        parent->r = new_node;
    }
    
    return t;
}





tree find_min_in_right(tree t)
{
    if (is_empty(t))
    {
        return NULL;
    }
    while (!is_empty(t->l))
    {
        t = t->l;
    }
    return t;
}
tree delete_node(tree t, int val)
{
    if (is_empty(t)) return t;
    
    tree current = t;
    tree parent = NULL;
    int is_left_child = 0;
    
    // Поиск узла для удаления
    while (current != NULL && current->val != val)
    {
        parent = current;
        
        if (val < current->val)
        {
            is_left_child = 1;
            current = current->l;
        }
        else
        {
            is_left_child = 0;
            current = current->r;
        }
    }
    
    // Если узел не найден
    if (current == NULL) return t;
    
    // Случай 1: Узел - лист (нет детей)
    if (current->l == NULL && current->r == NULL)
    {
        if (current == t) // Удаляем корень
        {
            free(current);
            return NULL;
        }
        
        if (is_left_child)
            parent->l = NULL;
        else
            parent->r = NULL;
        
        free(current);
    }
    
    // Случай 2: Узел имеет только правого ребенка
    else if (current->l == NULL)
    {
        if (current == t)
        {
            tree temp = current->r;
            free(current);
            return temp;
        }
        
        if (is_left_child)
            parent->l = current->r;
        else
            parent->r = current->r;
        
        free(current);
    }
    
    // Случай 3: Узел имеет только левого ребенка
    else if (current->r == NULL)
    {
        if (current == t)
        {
            tree temp = current->l;
            free(current);
            return temp;
        }
        
        if (is_left_child)
            parent->l = current->l;
        else
            parent->r = current->l;
        
        free(current);
    }
    
    // Случай 4: Узел имеет двух детей
    else
    {
        // Находим минимальный элемент в правом поддереве
        tree min_parent = current;
        tree min_node = current->r;
        int is_min_left_child = 0;
        
        while (min_node->l != NULL)
        {
            min_parent = min_node;
            min_node = min_node->l;
            is_min_left_child = 1;
        }
        
        // Копируем значение
        current->val = min_node->val;
        
        // Удаляем минимальный узел
        if (is_min_left_child)
            min_parent->l = min_node->r;
        else
            min_parent->r = min_node->r;
        
        free(min_node);
    }
    
    return t;
}


// void print_tree(tree t, int depth)
// {
//     if (t == NULL) return;
    
//     // Сначала печатаем правое поддерево (для визуализации сверху вниз)
//     print_tree(t->r, depth + 1);
    
//     // Печатаем текущий узел с отступом
//     for (int i = 0; i < depth; i++)
//     {
//         printf("    "); // 4 пробела на уровень глубины
//     }
//     printf("%d\n", t->val);
    
//     // Печатаем левое поддерево
//     print_tree(t->l, depth + 1);
// }






































// tree insert(tree t, int val)
// {
//     if (is_empty(t))
//     {
//         return build_tree(val, empty_tree(), empty_tree());
//     }

//     if (val < value(t))
//     {
//         tree new_left = insert(left(t), val);
//         tree new_t = build_tree(value(t), new_left, right(t));
//         return new_t;
//     }

//     else if (val > value(t))
//     {
//         tree new_right = insert(right(t), val);
//         tree new_t = build_tree(value(t), left(t), new_right);
//         return new_t;
//     }

//     else
//     {
//         return t;
//     }

// }





// tree delete_node(tree t, int val)
// {
//     if (is_empty(t))
//     {
//         return t;
//     }

//     if (val < value(t))
//     {
//         delete_node(t->l, val);
//     }
//     else if (val > value(t))
//     {
//         delete_node(t->r, val);
//     }
//     else
//     {
//         if (is_empty(t->l) && is_empty(t->r))
//         {
//             free(t);
//             return(NULL);
//         }
        
//         else if (t->l == NULL)
//         {
//             tree temp = t->r;
//             free(t);
//             return temp;
//         }
//         else if (t->r == NULL)
//         {
//             tree temp = t->l;
//             free(t);
//             return temp;
//         }

//         else
//         {
//             tree min_right = find_min_in_right(t->r);
            
        
//             t->val = min_right->val;
            
            
//             t->r = delete_node(t->r, min_right->val);
//         }
//     }
//     return t;
// }











