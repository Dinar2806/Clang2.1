#include <stdio.h>
#include <stdlib.h>

typedef struct node node;
typedef node* tree;

struct node 
{
    double val;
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
    if (is_empty(t))
    {
        return build_tree(val, empty_tree(), empty_tree());
    }

    if (val < value(t))
    {
        tree new_left = insert(left(t), val);
        tree new_t = build_tree(value(t), new_left, right(t));
        return new_t;
    }
    else if (val > value(t))
    {
        tree new_right = insert(right(t), val);
        tree new_t = build_tree(value(t), left(t), new_right);
        return new_t;
    }
    else
    {
        return t;
    }
}



tree find_min_in_right(tree t)
{
    if (is_empty(t))
    {
        return NULL;
    }
    while (!is_empty(t->l))  // ИСПРАВЛЕНО
    {
        t = t->l;
    }
    return t;
}

tree delete(tree t, int val)
{
    if (is_empty(t))
    {
        return t;
    }

    if (val < value(t))
    {
        t->l = delete(t->l, val);  // ИСПРАВЛЕНО
    }
    else if (val > value(t))
    {
        t->r = delete(t->r, val);  // ИСПРАВЛЕНО
    }
    else
    {
        // Случай 1: лист
        if (is_empty(t->l) && is_empty(t->r))
        {
            free(t);
            return NULL;
        }
        // Случай 2: только правый ребенок
        else if (t->l == NULL)
        {
            tree temp = t->r;
            free(t);
            return temp;
        }
        // Случай 2: только левый ребенок
        else if (t->r == NULL)
        {
            tree temp = t->l;
            free(t);
            return temp;
        }
        // Случай 3: два ребенка
        else
        {
            tree min_right = find_min_in_right(t->r);
            t->val = min_right->val;
            t->r = delete(t->r, min_right->val);
        }
    }
    return t;
}

void print_tree(tree t)
{
    if (t == NULL) return;
    print_tree(t->l);
    printf("%d ", (int)t->val);
    print_tree(t->r);
}

int main()
{
    tree root = empty_tree();

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Исходное дерево: ");
    print_tree(root);
    printf("\n");

    // Тестирование удаления
    root = delete(root, 20);  // удаляем лист
    printf("После удаления 20: ");
    print_tree(root);
    printf("\n");

    root = delete(root, 30);  // удаляем узел с одним ребенком
    printf("После удаления 30: ");
    print_tree(root);
    printf("\n");

    root = delete(root, 50);  // удаляем корень (два ребенка)
    printf("После удаления 50: ");
    print_tree(root);
    printf("\n");

    destroy(root);
    return 0;
}