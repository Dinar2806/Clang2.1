#include <stdio.h>
#include <stdlib.h>
#include "structs.h"





void get_leaf(tree t)
{
    
    int _capacity = 10;

    tree* current_level = malloc(sizeof(tree) * _capacity);
    tree* next_level = malloc(sizeof(tree) * _capacity);

    
    int current_count = 0;

    current_level[current_count] = t;
    current_count++;

    while (current_count > 0)
    {
        int next_count = 0;
        int leaf_found = 0; // флаг, говорящий о том, что на этом уровне искомое значение 

        for (int i = 0; i < current_count; i++)
        {
            tree curr = current_level[i];

            if (is_empty(curr->l) && is_empty(curr->r))
            {
                printf("%d ", curr->val);
                leaf_found = 1;
            }

            if (!leaf_found)
            {
                if (next_count + 2 > _capacity)
                {
                    _capacity *= 2;
                    current_level = realloc(current_level, sizeof(tree) * _capacity);
                    next_level = realloc(next_level, sizeof(tree) * _capacity);
                }

                if (curr->l) next_level[next_count++] = curr->l;
                if (curr->r) next_level[next_count++] = curr->r;
            }
        }
        
        if (leaf_found) break;

        // "Переливаем" следующий уровень в текущий
        for (int i = 0; i < next_count; i++) {
            current_level[i] = next_level[i];
        }
        current_count = next_count;

    }

}