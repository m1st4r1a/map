#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "map.h"

void insBST(struct BSTMap *node, int key, char type, int dec, char *str){
    if (key == node->key){
        if (type == 1){
            node->str = NULL;
            node->dec = dec;
        }else{
            node->str = str;
        }
    }else if (key < node->key){
        if (node->left == NULL){
            struct BSTMap *temp = calloc(1, sizeof(struct BSTMap));

            temp->key = key;
            node->left = temp;
        }

        insBST(node->left, key, type, dec, str);
    }else if (key > node->key){
        if (node->right == NULL){
            struct BSTMap *temp = calloc(1, sizeof(struct BSTMap));

            temp->key = key;
            node->right = temp;
        }

        insBST(node->right, key, type, dec, str);
    }
}

void searchBST(struct BSTMap *node, int key){
    if (key == node->key){
        if (node->str == NULL)
            printf("%d\n", node->dec);
        else
            printf("%s\n", node->str);
    }else if (key < node->key){
        if (node->left != NULL)
            searchBST(node->left, key);
    }else if (key > node->key){
        if (node->right != NULL)
            searchBST(node->right, key);
    }
}

struct BSTMap* deleteBST(struct BSTMap *node, int key, struct BSTMap *need){
    if (need != NULL && node->left == NULL){
        if (node->left == NULL && node->right == NULL){
            if (need->str != NULL)
                free(need->str);

            need->key = node->key;
            need->dec = node->dec;
            need->str = node->str;

            free(node);
            return NULL;
        }else{
            if (need->str != NULL)
                free(need->str);

            need->key = node->key;
            need->dec = node->dec;
            need->str = node->str;

            struct BSTMap* temp = node->right;
            free(node);
            return temp;
        }
    }else if (need != NULL){
        if (node->left != NULL){
            struct BSTMap* temp = deleteBST(node->left, key, need);

            if (temp != node->left)
                node->left = temp;
        }
    }else if (key == node->key){
        if (node->left == NULL && node->right == NULL){
            if (node->str != NULL)
                free(node->str);
            free(node);
            return NULL;
        }else if (node->left == NULL){
            if (node->str != NULL)
                free(node->str);
            struct BSTMap* temp = node->right;
            free(node);
            return temp;
        }else if (node->right == NULL){
            if (node->str != NULL)
                free(node->str);
            struct BSTMap* temp = node->left;
            free(node);
            return temp;
        }else if (node->left != NULL && node->right != NULL){
            if (node->right != NULL){
                struct BSTMap* temp = deleteBST(node->right, key, node);

                if (temp != node->right)
                    node->right = temp;
            }
        }
    }else if (key < node->key){
        if (node->left != NULL){
            struct BSTMap* temp = deleteBST(node->left, key, need);

            if (temp != node->left)
                node->left = temp;
        }
    }else if (key > node->key){
        if (node->right != NULL){
            struct BSTMap* temp = deleteBST(node->right, key, need);

            if (temp != node->right)
                node->right = temp;
        }
    }

    return node;
}

void printBST(struct BSTMap *node){
    if (node->left != NULL)
        printBST(node->left);
        
    if (node->str == NULL)
        printf("%d\n", node->dec);
    else
        printf("%s\n", node->str);

    if (node->right != NULL)
        printBST(node->right);
}


void split(struct BMap *node, int i){
    struct BMap *child = node->children[i];
    struct BMap *new_child = calloc(1, sizeof(struct BMap));
    new_child->n = T - 1;
    
    for (int j = 0; j < T - 1; j++){
        new_child->keys[j] = child->keys[j + T];
        new_child->dec[j] = child->dec[j + T];
        new_child->str[j] = child->str[j + T];
    }
    
    if (child->children[0] != NULL){
        for (int j = 0; j < T; j++){
            new_child->children[j] = child->children[j + T];
        }
        for (int j = T; j <= 2*T - 1; j++){
            child->children[j] = NULL;
        }
    }
    
    child->n = T - 1;
    
    for (int j = node->n; j >= i + 1; j--){
        node->children[j + 1] = node->children[j];
    }
    node->children[i + 1] = new_child;
    
    for (int j = node->n - 1; j >= i; j--){
        node->keys[j + 1] = node->keys[j];
        node->dec[j + 1] = node->dec[j];
        node->str[j + 1] = node->str[j];
    }
    
    node->keys[i] = child->keys[T - 1];
    node->dec[i] = child->dec[T - 1];
    node->str[i] = child->str[T - 1];
    node->n++;
}

void insB(struct BMap *node, int key, char type, int dec, char *str){
    for (int i = 0; i < node->n; i++){
        if (key == node->keys[i]){
            if (type == 1){
                node->dec[i] = dec;
            }else{
                node->str[i] = str;
            }
            return;
        }
    }
    
    char flag = 1;
    for (int i = 0; i < node->n; i++){
        if (key < node->keys[i]){
            if (node->children[i] != NULL){
                if (node->children[i]->n == T*2-1){
                    split(node, i);

                    if (key == node->keys[i]){
                        if (type == 1){
                            node->dec[i] = dec;
                        }else{
                            node->str[i] = str;
                        }
                        return;
                    }
                    if (key > node->keys[i]){
                        i++;
                    }
                }
                insB(node->children[i], key, type, dec, str);
            }else{
                for (int j = node->n; j > i; j--){
                    node->keys[j] = node->keys[j-1];
                    node->dec[j] = node->dec[j-1];
                    node->str[j] = node->str[j-1];
                }
                node->keys[i] = key;
                if (type == 1){
                    node->dec[i] = dec;
                    node->str[i] = NULL;
                }else{
                    node->str[i] = str;
                    node->dec[i] = 0;
                }
                node->n++;
            }
            flag = 0;
            break;
        }
    }
    
    if (flag){
        int i = node->n;
        if (node->children[i] != NULL){
            if (node->children[i]->n == T*2-1){
                split(node, i);

                if (key == node->keys[i]){
                    if (type == 1){
                        node->dec[i] = dec;
                    }else{
                        node->str[i] = str;
                    }
                    return;
                }
                if (key > node->keys[i]){
                    i++;
                }
            }
            insB(node->children[i], key, type, dec, str);
        }else{
            node->keys[i] = key;
            if (type == 1){
                node->dec[i] = dec;
                node->str[i] = NULL;
            }else{
                node->str[i] = str;
                node->dec[i] = 0;
            }
            node->n++;
        }
    }
}


char deleteREAL(struct BMap *node, int key){
    if (node->children[0] == NULL){
        char flag = 0;
        for (int i = 0; i < node->n; i++){
            if (key == node->keys[i]){
                flag = 1;
            }
            if (flag){
                node->keys[i] = node->keys[i+1];
                node->dec[i] = node->dec[i+1];
                node->str[i] = node->str[i+1];
            }
        }
        node->n--;
    }else{
        for (int i = 0; i < node->n; i++){
            if (key == node->keys[i]){
                char flag = 0;

                struct BMap *temp = node->children[i];
                while(temp->children[0] != NULL){
                    temp = temp->children[temp->n];
                }
                if (temp->n > 1){
                    node->keys[i] = temp->keys[temp->n-1];
                    node->dec[i] = temp->dec[temp->n-1];
                    node->str[i] = temp->str[temp->n-1];
                    (temp->n)--;
                }else{
                    if (node->children[i+1] != NULL){
                        temp = node->children[i+1];
                        while(temp->children[0] != NULL){
                            temp = temp->children[0];
                        }

                        if (temp->n > 1){
                            node->keys[i] = temp->keys[0];
                            node->dec[i] = temp->dec[0];
                            node->str[i] = temp->str[0];

                            for (int j = 0; j < temp->n; j++){
                                temp->keys[j] = temp->keys[j+1];
                                temp->dec[j] = temp->dec[j+1];
                                temp->str[j] = temp->str[j+1];
                            }
                            (temp->n)--;
                        }else{
                            flag = 1;
                        }
                    }
                    
                }

                if (flag){
                    return 1;
                }
            }
        }
    }

    return 0;
}

void deleteB(struct BMap *node, int key) {
    char flag = 1;
    
    for (int i = 0; i < node->n; i++){
        if (key == node->keys[i]){
            char check = 0;
            check = deleteREAL(node, key);

            if (check){
                return 1;
            }

            return 0;
        }else if (key < node->keys[i]){
            if (node->children[i] != NULL){
                deleteB(node->children[i], key);
            }
            flag = 0;
            break;
        }
    }
    
    if (flag){
        if (node->children[node->n] != NULL){
            deleteB(node->children[node->n], key);
        }
    }

    return 0;
}




void searchB(struct BMap *node, int key){
    char flag = 1;
    
    for (int i = 0; i < node->n; i++){
        if (key == node->keys[i]){
            if (node->str[i] == NULL)
                printf("%d\n", node->dec[i]);
            else
                printf("%s\n", node->str[i]);
            return;
        }else if (key < node->keys[i]){
            if (node->children[i] != NULL){
                searchB(node->children[i], key);
            }
            flag = 0;
            break;
        }
    }
    
    if (flag){
        if (node->children[node->n] != NULL){
            searchB(node->children[node->n], key);
        }
    }
}

void printB(struct BMap *node){
    for (int i = 0; i < node->n; i++){
        if (node->children[i] != NULL)
            printB(node->children[i]);
        
        if (node->str[i] == NULL)
            printf("%d\n", node->dec[i]);
        else
            printf("%s\n", node->str[i]);
    }

    if (node->children[node->n] != NULL){
        printB(node->children[node->n]);
    }
}