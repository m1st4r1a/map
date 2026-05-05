#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "map.h"

BSTMap *root;
BMap *broot;
RBMap *rbroot;

BMap* insertB_wrap(BMap *root, int key, char type, int dec, char *str){
    if (root->n == 2*T - 1){
        BMap *new_root = calloc(1, sizeof(BMap));
        new_root->children[0] = root;
        new_root->n = 0;
        split(new_root, 0);
        insB(new_root, key, type, dec, str);
        return new_root;
    }
    insB(root, key, type, dec, str);
    return root;
}

void testerBST(int n) {
    int *keys = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) keys[i] = i + 1;

    clock_t start, end;
    double ins_time, search_time, del_time;

    start = clock();
    for (int i = 0; i < n; i++) insBST(root, keys[i], 1, keys[i], NULL);
    end = clock();
    ins_time = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < n; i++) searchBST(root, keys[i]);
    end = clock();
    search_time = (double)(end - start) / CLOCKS_PER_SEC;

    int height = heightBST(root);

    start = clock();
    for (int i = 0; i < n/2; i++) root = deleteBST(root, keys[i], NULL);
    end = clock();
    del_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Вставка: %.6f | Поиск: %.6f | Удаление: %.6f | Высота: %d\n",
           ins_time, search_time, del_time, height);
    free(keys);
}

void testerB(int n) {
    int *keys = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) keys[i] = i + 1;

    clock_t start, end;
    double ins_time, search_time, del_time;

    start = clock();
    for (int i = 0; i < n; i++) broot = insertB_wrap(broot, keys[i], 1, keys[i], NULL);
    end = clock();
    ins_time = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < n; i++) searchB(broot, keys[i]);
    end = clock();
    search_time = (double)(end - start) / CLOCKS_PER_SEC;

    int height = heightB(broot);

    start = clock();
    for (int i = 0; i < n/2; i++) deleteB(broot, keys[i]);
    end = clock();
    del_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Вставка: %.6f | Поиск: %.6f | Удаление: %.6f | Высота: %d\n",
           ins_time, search_time, del_time, height);
    free(keys);
}

void testerRB(int n) {
    int *keys = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) keys[i] = i + 1;

    clock_t start, end;
    double ins_time, search_time, del_time;

    start = clock();
    for (int i = 0; i < n; i++){
        insRB(rbroot, keys[i], 1, keys[i], NULL);
        while (rbroot->parent != NULL)
            rbroot = rbroot->parent;
        rbroot->color = BLACK;
    }
    end = clock();
    ins_time = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < n; i++) searchBST((BSTMap*)rbroot, keys[i]);
    end = clock();
    search_time = (double)(end - start) / CLOCKS_PER_SEC;

    int height = heightBST((BSTMap*)rbroot);

    start = clock();
    for (int i = 0; i < n/2; i++) deleteRB(rbroot, keys[i]);
    end = clock();
    del_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Вставка: %.6f | Поиск: %.6f | Удаление: %.6f | Высота: %d\n",
           ins_time, search_time, del_time, height);
    free(keys);
}


int main(){
    root = calloc(1, sizeof(BSTMap));
    root->key = 0;
    
    broot = calloc(1, sizeof(BMap));
    broot->keys[0] = 0;
    broot->n = 1;

    rbroot = calloc(1, sizeof(RBMap));
    rbroot->key = 0;
    rbroot->color = BLACK;
    
    printf("\nВведите команду\n\n");

    char buffer[64];
    scanf("%s", buffer);

    while(strcmp(buffer, "exit") != 0){
        if (strcmp(buffer, "visualize") == 0){
            printf("1 - BST, 2 - BTree, 3 - RBTree\n");

            char flag;
            scanf("%hhd", &flag);

            printf("\n");

            if (flag == 1)
                visualizeBST(root);
            else if (flag == 2)
                visualizeB(broot);
            else if (flag == 3)
                visualizeBST(rbroot);
        }else if (strcmp(buffer, "tester") == 0){
            printf("1 - BST, 2 - BTree, 3 - RBTree\n");

            char flag;
            scanf("%hhd", &flag);

            printf("\n");

            if (flag == 1)
                testerBST(100);
            else if (flag == 2)
                testerB(100);
            else if (flag == 3)
                testerRB(100);
        }else if (strcmp(buffer, "insert") == 0){
            printf("1 - BST, 2 - BTree, 3 - RBTree\n");

            char flag;
            scanf("%hhd", &flag);

            if (flag == 1){
                printf("Введите ключ\n");

                int key;
                scanf("%d", &key);

                printf("1 - digital, 2 - string\n");
                scanf("%hhd", &flag);

                if (flag == 1){
                    int d;
                    scanf("%d", &d);

                    insBST(root, key, flag, d, NULL);
                }else if (flag == 2){
                    char s[64];
                    scanf("%s", s);

                    insBST(root, key, flag, 0, s);
                }
            }else if (flag == 2){
                printf("Введите ключ\n");

                int key;
                scanf("%d", &key);

                printf("1 - digital, 2 - string\n");
                scanf("%hhd", &flag);

                if (flag == 1){
                    int d;
                    scanf("%d", &d);

                    broot = insertB_wrap(broot, key, flag, d, NULL);
                }else if (flag == 2){
                    char s[64];
                    scanf("%s", s);

                    broot = insertB_wrap(broot, key, flag, 0, s);
                }
            }else if (flag == 3){
                printf("Введите ключ\n");

                int key;
                scanf("%d", &key);

                printf("1 - digital, 2 - string\n");
                scanf("%hhd", &flag);

                if (flag == 1){
                    int d;
                    scanf("%d", &d);

                    insRB(rbroot, key, flag, d, NULL);
                }else if (flag == 2){
                    char s[64];
                    scanf("%s", s);

                    insRB(rbroot, key, flag, 0, s);
                }

                while (rbroot->parent != NULL)
                    rbroot = rbroot->parent;
                rbroot->color = BLACK;
            }
        }else if (strcmp(buffer, "search") == 0){
            printf("Введите ключ\n");
            int key;
            scanf("%d", &key);

            printf("1 - BST, 2 - BTree, 3 - RBTree\n");
            char flag;
            scanf("%hhd", &flag);

            printf("\n");

            if (flag == 1){
                searchBST(root, key);
            }else if (flag == 2){
                searchB(broot, key);
            }else if (flag == 3){
                searchBST((BSTMap*)rbroot, key);
            }
        }else if (strcmp(buffer, "delete") == 0){
            printf("Введите ключ\n");
            int key;
            scanf("%d", &key);

            printf("1 - BST, 2 - BTree, 3 - RBTree\n");
            char flag;
            scanf("%hhd", &flag);

            if (flag == 1)
                deleteBST(root, key, NULL);
            else if (flag == 2)
                deleteB(broot, key);
            else if (flag == 3)
                deleteRB(rbroot, key);
        }else if (strcmp(buffer, "print") == 0){
            printf("1 - BST, 2 - BTree, 3 - RBTree\n");
            char flag;
            scanf("%hhd", &flag);

            printf("\n");

            if (flag == 1){
                printBST(root);
            }else if (flag == 2){
                printB(broot);
            }else if (flag == 3){
                printBST((BSTMap*)rbroot);
            }
        }

        printf("\nВведите команду\n\n");
        scanf("%s", buffer);
    }
}