#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "map.h"

BSTMap *root;
BMap *broot;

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

void tester(int n, char type) {
    int *keys = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) keys[i] = i + 1;
    
    clock_t start, end;
    double ins_time, search_time, del_time;
    int height = 0;
    
    start = clock();
    if (type == 1) {
        for (int i = 0; i < n; i++) insBST(root, keys[i], 1, keys[i], NULL);
    } else {
        for (int i = 0; i < n; i++) broot = insertB_wrap(broot, keys[i], 1, keys[i], NULL);
    }
    end = clock();
    ins_time = (double)(end - start) / CLOCKS_PER_SEC;
    
    start = clock();
    if (type == 1) {
        for (int i = 0; i < n; i++) searchBST(root, keys[i]);
    } else {
        for (int i = 0; i < n; i++) searchB(broot, keys[i]);
    }
    end = clock();
    search_time = (double)(end - start) / CLOCKS_PER_SEC;

    if (type == 1) height = heightBST(root);
    else height = heightB(broot);
    
    start = clock();
    if (type == 1) {
        for (int i = 0; i < n/2; i++) root = deleteBST(root, keys[i], NULL);
    } else {
        for (int i = 0; i < n/2; i++) deleteB(broot, keys[i]);
    }
    end = clock();
    del_time = (double)(end - start) / CLOCKS_PER_SEC;
    
    
    printf("Вставка: %.6f | Поиск: %.6f | Удаление: %.6f | Высота: %d\n", 
           ins_time, search_time, del_time, height);
    
    free(keys);
}

int heightBST(BSTMap *node) {
    if (node == NULL) return 0;
    int l = heightBST(node->left);
    int r = heightBST(node->right);
    return 1 + (l > r ? l : r);
}

int heightB(BMap *node) {
    if (node == NULL || node->children[0] == NULL) return 1;
    return 1 + heightB(node->children[0]);
}


int main(){
    printf("=== BST MAP ===\n");
    root = calloc(1, sizeof(BSTMap));
    root->key = 1;
    
    broot = calloc(1, sizeof(BMap));
    broot->keys[0] = 1;
    broot->n = 1;
    
    printf("Введите команду\n");

    char buffer[64];
    scanf("%s", buffer);

    while(strcmp(buffer, "exit") != 0){
        if (strcmp(buffer, "tester") == 0){
            printf("1 - BST, 2 - BTree\n");

            char flag;
            scanf("%hhd", &flag);

            printf("\n");

            tester(18, flag);
        }else if (strcmp(buffer, "insert") == 0){
            printf("1 - BST, 2 - BTree\n");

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
            }else{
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
            }
        }else if (strcmp(buffer, "search") == 0){
            printf("Введите ключ\n");
            int key;
            scanf("%d", &key);

            printf("1 - BST, 2 - BTree\n");
            char flag;
            scanf("%hhd", &flag);

            printf("\n");

            if (flag == 1){
                searchBST(root, key);
            }else{
                searchB(broot, key);
            }
        }else if (strcmp(buffer, "delete") == 0){
            printf("Введите ключ\n");
            int key;
            scanf("%d", &key);

            printf("1 - BST, 2 - BTree\n");
            char flag;
            scanf("%hhd", &flag);

            if (flag == 1){
                deleteBST(root, key, NULL);
            }else{
                searchB(broot, key);
            }
        }else if (strcmp(buffer, "print") == 0){
            printf("1 - BST, 2 - BTree\n");
            char flag;
            scanf("%hhd", &flag);

            printf("\n");

            if (flag == 1){
                printBST(root);
            }else{
                printB(broot);
            }
        }

        printf("Введите команду\n");
        scanf("%s", buffer);
    }
}