#include <stdio.h>
#include <stdlib.h>
#include "structs.h"
#include "get_leaf.h"
#include "string.h"

// дестрой итеративно, принт итеративно, ЕОФ обработать



void cli(tree *t, char* command)
{

    
    int val = 0;
    
    // Разбираем команду
    char *cmd = strtok(command, " ");
    char *val_str = strtok(NULL, " ");

    
    
    if (val_str != NULL) 
    {
        val = atoi(val_str);
    }
    
    // Сравниваем с полными названиями команд
    if (strcmp(cmd, "init") == 0) // инициализация
    {
        if (*t != NULL)
        {
            destroy(*t);
        }
        *t = empty_tree();
        printf("Дерево инициализировано\n");
    }
    else if (strcmp(cmd, "insert") == 0 || strcmp(cmd, "i") == 0) // добавление
    {
        if (val_str == NULL) {
            printf("Ошибка: укажите значение\n");
            return;
        }
        *t = insert(*t, val);
        printf("Добавлено %d\n", val);
    }
    else if (strcmp(cmd, "delete") == 0) // удаление
    {
        if (val_str == NULL) {
            printf("Ошибка: укажите значение\n");
            return;
        }
        *t = delete_node(*t, val);
        printf("Удалено %d\n", val);
    }
    else if (strcmp(cmd, "print") == 0) // вывод дерева
    {
        if (is_empty(*t))
            printf("Дерево пусто\n");
        else
        {
            printf("Дерево:\n");
            print_tree(*t, 0);
        }
    }
    else if (strcmp(cmd, "leaf") == 0) // вывод листьев
    {
        if (is_empty(*t))
            printf("Дерево пусто\n");
        else
        {
            printf("Листья: ");
            get_leaf(*t);
            printf("\n");
        }
    }
    else if (strcmp(cmd, "help") == 0) // помощь
    {
        printf("Команды:\n");
        printf("  init           - инициализация (очистка)\n");
        printf("  insert <число> - добавить\n");
        printf("  delete <число> - удалить\n");
        printf("  print          - вывести дерево\n");
        printf("  leaf           - вывести листья\n");
        printf("  quit           - выход\n");
    }
    else if (strcmp(cmd, "quit") == 0) // выход
    {
        printf("Выход\n");
    }
    else
    {
        printf("Неизвестная команда. Введите help для помощи\n");
    }
}



int main()
{
    tree root = empty_tree();
    char command[100];
    
    printf("Управление деревом (help - помощь)\n");
    int c;
    while(1)
    {
        printf("> ");
        if(fgets(command, sizeof(command), stdin) != NULL)
        {
            command[strcspn(command, "\n")] = 0;  // убираем \n
            
            if (strlen(command) == 0)
            {
                printf("Введите команду!\n");
                continue;
            }
            
            if (strcmp(command, "quit") == 0)
            {
                if (root != NULL)
                    destroy(root);
                printf("Выход...\n");
                break;
            }
            
            cli(&root, command);
        }

        else 
        {
            return 0;
        }
        
        
        
        
        
    }
    
    return 0;
}


