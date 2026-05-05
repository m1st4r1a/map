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

void merge(struct BMap *parent, int idx){
    struct BMap *child = parent->children[idx];

    if (idx < parent->n){
        struct BMap *right = parent->children[idx+1];
        if (right->n > T-1){
            child->keys[child->n] = parent->keys[idx];
            child->dec[child->n] = parent->dec[idx];
            child->str[child->n] = parent->str[idx];
            child->children[child->n+1] = right->children[0];
            child->n++;

            parent->keys[idx] = right->keys[0];
            parent->dec[idx] = right->dec[0];
            parent->str[idx] = right->str[0];

            for (int j = 0; j < right->n-1; j++){
                right->keys[j] = right->keys[j+1];
                right->dec[j] = right->dec[j+1];
                right->str[j] = right->str[j+1];
                right->children[j] = right->children[j+1];
            }
            right->children[right->n-1] = right->children[right->n];
            right->children[right->n] = NULL;
            right->n--;
            return;
        }
    }

    if (idx > 0){
        struct BMap *left = parent->children[idx-1];
        if (left->n > T-1){
            for (int j = child->n; j > 0; j--){
                child->keys[j] = child->keys[j-1];
                child->dec[j] = child->dec[j-1];
                child->str[j] = child->str[j-1];
                child->children[j+1] = child->children[j];
            }
            child->children[1] = child->children[0];
            child->keys[0] = parent->keys[idx-1];
            child->dec[0] = parent->dec[idx-1];
            child->str[0] = parent->str[idx-1];
            child->children[0] = left->children[left->n];
            child->n++;

            parent->keys[idx-1] = left->keys[left->n-1];
            parent->dec[idx-1] = left->dec[left->n-1];
            parent->str[idx-1] = left->str[left->n-1];
            left->children[left->n] = NULL;
            left->n--;
            return;
        }
    }

    // некому занять - сливаем с правым если есть, иначе с левым
    if (idx < parent->n){
        struct BMap *right = parent->children[idx+1];

        child->keys[child->n] = parent->keys[idx];
        child->dec[child->n] = parent->dec[idx];
        child->str[child->n] = parent->str[idx];
        child->children[child->n+1] = right->children[0];
        child->n++;

        for (int j = 0; j < right->n; j++){
            child->keys[child->n] = right->keys[j];
            child->dec[child->n] = right->dec[j];
            child->str[child->n] = right->str[j];
            child->children[child->n+1] = right->children[j+1];
            child->n++;
        }

        for (int j = idx; j < parent->n-1; j++){
            parent->keys[j] = parent->keys[j+1];
            parent->dec[j] = parent->dec[j+1];
            parent->str[j] = parent->str[j+1];
            parent->children[j+1] = parent->children[j+2];
        }
        parent->children[parent->n] = NULL;
        parent->n--;
        free(right);
    } else {
        struct BMap *left = parent->children[idx-1];

        left->keys[left->n] = parent->keys[idx-1];
        left->dec[left->n] = parent->dec[idx-1];
        left->str[left->n] = parent->str[idx-1];
        left->children[left->n+1] = child->children[0];
        left->n++;

        for (int j = 0; j < child->n; j++){
            left->keys[left->n] = child->keys[j];
            left->dec[left->n] = child->dec[j];
            left->str[left->n] = child->str[j];
            left->children[left->n+1] = child->children[j+1];
            left->n++;
        }

        for (int j = idx-1; j < parent->n-1; j++){
            parent->keys[j] = parent->keys[j+1];
            parent->dec[j] = parent->dec[j+1];
            parent->str[j] = parent->str[j+1];
            parent->children[j+1] = parent->children[j+2];
        }
        parent->children[parent->n] = NULL;
        parent->n--;
        free(child);
    }
}

char deleteREAL(struct BMap *node, int key){
    if (node->children[0] == NULL){
        char flag = 0;
        for (int i = 0; i < node->n; i++){
            if (key == node->keys[i]) flag = 1;
            if (flag){
                node->keys[i] = node->keys[i+1];
                node->dec[i] = node->dec[i+1];
                node->str[i] = node->str[i+1];
            }
        }
        node->n--;
        return (node->n < T-1) ? 1 : 0;
    }

    for (int i = 0; i < node->n; i++){
        if (key != node->keys[i]) continue;

        struct BMap *temp = node->children[i];
        while(temp->children[0] != NULL)
            temp = temp->children[temp->n];
        if (temp->n > T-1){
            node->keys[i] = temp->keys[temp->n-1];
            node->dec[i] = temp->dec[temp->n-1];
            node->str[i] = temp->str[temp->n-1];
            temp->n--;
            return 0;
        }

        temp = node->children[i+1];
        while(temp->children[0] != NULL)
            temp = temp->children[0];
        if (temp->n > T-1){
            node->keys[i] = temp->keys[0];
            node->dec[i] = temp->dec[0];
            node->str[i] = temp->str[0];
            for (int j = 0; j < temp->n-1; j++){
                temp->keys[j] = temp->keys[j+1];
                temp->dec[j] = temp->dec[j+1];
                temp->str[j] = temp->str[j+1];
            }
            temp->n--;
            return 0;
        }

        struct BMap *left = node->children[i];
        struct BMap *right = node->children[i+1];

        left->keys[left->n] = node->keys[i];
        left->dec[left->n] = node->dec[i];
        left->str[left->n] = node->str[i];
        left->children[left->n+1] = right->children[0];
        left->n++;

        for (int j = 0; j < right->n; j++){
            left->keys[left->n] = right->keys[j];
            left->dec[left->n] = right->dec[j];
            left->str[left->n] = right->str[j];
            left->children[left->n+1] = right->children[j+1];
            left->n++;
        }

        for (int j = i; j < node->n-1; j++){
            node->keys[j] = node->keys[j+1];
            node->dec[j] = node->dec[j+1];
            node->str[j] = node->str[j+1];
            node->children[j+1] = node->children[j+2];
        }
        node->children[node->n] = NULL;
        node->n--;
        free(right);

        deleteREAL(left, key);
        return (node->n < T-1) ? 1 : 0;
    }
    return 0;
}

char deleteB(struct BMap *node, int key){
    char flag = 1;

    for (int i = 0; i < node->n; i++){
        if (key == node->keys[i]){
            return deleteREAL(node, key);
        } else if (key < node->keys[i]){
            if (node->children[i] != NULL){
                char needMerge = deleteB(node->children[i], key);
                if (needMerge) merge(node, i);
            }
            flag = 0;
            break;
        }
    }

    if (flag && node->children[node->n] != NULL){
        char needMerge = deleteB(node->children[node->n], key);
        if (needMerge) merge(node, node->n);
    }

    return (node->n < T-1) ? 1 : 0;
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


void rotateRight(struct RBMap *node){
    struct RBMap *left = node->left;
    
    node->left = left->right;
    if (left->right != NULL)
        left->right->parent = node;
    
    left->parent = node->parent;
    if (node->parent != NULL){
        if (node == node->parent->left)
            node->parent->left = left;
        else
            node->parent->right = left;
    }
    
    left->right = node;
    node->parent = left;
}

void rotateLeft(struct RBMap *node){
    struct RBMap *right = node->right;
    
    node->right = right->left;
    if (right->left != NULL)
        right->left->parent = node;
    
    right->parent = node->parent;
    if (node->parent != NULL){
        if (node == node->parent->left)
            node->parent->left = right;
        else
            node->parent->right = right;
    }
    
    right->left = node;
    node->parent = right;
}



void restitutioinsRB(struct RBMap *node){
    if (node->parent == NULL || node->parent->parent == NULL)
        return;
    if (node->parent == node->parent->parent->left){
        if (node->parent->parent->right != NULL && node->parent->parent->right->color == RED){
            node->parent->color = BLACK;
            node->parent->parent->right->color = BLACK;
            node->parent->parent->color = RED;
            restitutioinsRB(node->parent->parent);
        }else if (node == node->parent->left){
            node->parent->color = BLACK;
            node->parent->parent->color = RED;
            rotateRight(node->parent->parent);
        }else{
            rotateLeft(node->parent);
            node->color = BLACK;
            node->parent->color = RED;
            rotateRight(node->parent);
        }
    }else{
        if (node->parent->parent->left != NULL && node->parent->parent->left->color == RED){
            node->parent->color = BLACK;
            node->parent->parent->left->color = BLACK;
            node->parent->parent->color = RED;
            restitutioinsRB(node->parent->parent);
        }else if (node == node->parent->right){
            node->parent->color = BLACK;
            node->parent->parent->color = RED;
            rotateLeft(node->parent->parent);
        }else{
            rotateRight(node->parent);
            node->color = BLACK;
            node->parent->color = RED;
            rotateLeft(node->parent);
        }
    }
}

void insRB(struct RBMap *node, int key, char type, int dec, char *str){
    if (key == node->key){
        if (type == 1){
            node->str = NULL;
            node->dec = dec;
        }else{
            node->str = str;
        }
    }else if (key < node->key){
        if (node->left == NULL){
            struct RBMap *temp = calloc(1, sizeof(struct RBMap));
            temp->key = key;
            temp->color = RED;
            temp->parent = node;
            node->left = temp;

            if (type == 1){
                temp->dec = dec;
            }else{
                temp->str = str;
            }

            if (node->color == RED)
                restitutioinsRB(temp);

            return;
        }

        insRB(node->left, key, type, dec, str);
    }else if (key > node->key){
        if (node->right == NULL){
            struct RBMap *temp = calloc(1, sizeof(struct RBMap));
            temp->key = key;
            temp->color = RED;
            temp->parent = node;
            node->right = temp;

            if (type == 1){
                temp->dec = dec;
            }else{
                temp->str = str;
            }

            if (node->color == RED)
                restitutioinsRB(temp);

            return;
        }

        insRB(node->right, key, type, dec, str);
    }
}



void restitutiodelRB(struct RBMap *parent, char side){
    if (side == 0){
        if (parent->right->color == RED){
            parent->right->color = BLACK;
            parent->color = RED;
            rotateLeft(parent);
            restitutiodelRB(parent, 0);
        }else if ((parent->right->left == NULL || parent->right->left->color == BLACK) &&
                  (parent->right->right == NULL || parent->right->right->color == BLACK)){
            parent->right->color = RED;
            if (parent->color == BLACK && parent->parent != NULL)
                restitutiodelRB(parent->parent, parent->parent->left == parent ? 0 : 1);
            else
                parent->color = BLACK;
        }else{
            if (parent->right->right == NULL || parent->right->right->color == BLACK){
                parent->right->left->color = BLACK;
                parent->right->color = RED;
                rotateRight(parent->right);
            }
            parent->right->color = parent->color;
            parent->color = BLACK;
            if (parent->right->right != NULL)
                parent->right->right->color = BLACK;
            rotateLeft(parent);
        }
    }else{
        if (parent->left->color == RED){
            parent->left->color = BLACK;
            parent->color = RED;
            rotateRight(parent);
            restitutiodelRB(parent, 1);
        }else if ((parent->left->right == NULL || parent->left->right->color == BLACK) &&
                  (parent->left->left == NULL || parent->left->left->color == BLACK)){
            parent->left->color = RED;
            if (parent->color == BLACK && parent->parent != NULL)
                restitutiodelRB(parent->parent, parent->parent->left == parent ? 0 : 1);
            else
                parent->color = BLACK;
        }else{
            if (parent->left->left == NULL || parent->left->left->color == BLACK){
                parent->left->right->color = BLACK;
                parent->left->color = RED;
                rotateLeft(parent->left);
            }
            parent->left->color = parent->color;
            parent->color = BLACK;
            if (parent->left->left != NULL)
                parent->left->left->color = BLACK;
            rotateRight(parent);
        }
    }
}

void deleteRB(struct RBMap *node, int key){
    if (node == NULL) return;

    if (key < node->key){
        return deleteRB(node->left, key);
    }else if (key > node->key){
        return deleteRB(node->right, key);
    }else{
        if (node->left == NULL && node->right == NULL){
            if (node->str != NULL)
                free(node->str);
            Color color = node->color;
            struct RBMap *parent = node->parent;
            char side = (parent != NULL && parent->left == node) ? 0 : 1;
            if (parent != NULL){
                if (side == 0)
                    parent->left = NULL;
                else
                    parent->right = NULL;
            }
            free(node);
            if (color == BLACK && parent != NULL)
                restitutiodelRB(parent, side);
        }else if (node->left == NULL){
            node->key = node->right->key;
            node->dec = node->right->dec;
            node->str = node->right->str;
            Color color = node->color;
            free(node->right);
            node->right = NULL;
            if (color == BLACK)
                node->color = BLACK;
        }else if (node->right == NULL){
            node->key = node->left->key;
            node->dec = node->left->dec;
            node->str = node->left->str;
            Color color = node->color;
            free(node->left);
            node->left = NULL;
            if (color == BLACK)
                node->color = BLACK;
        }else{
            struct RBMap *temp = node->right;
            while (temp->left != NULL)
                temp = temp->left;
            node->key = temp->key;
            node->dec = temp->dec;
            node->str = temp->str;
            deleteRB(node->right, temp->key);
        }
    }
    
    return;
}


//                                                  == ВИЗУАЛИЗАЦИЯ ==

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


void readBST(BSTMap *node, char buf[][200], int row, int col, int offset) {
    if (node == NULL) return;
    
    char tmp[20];
    int len = sprintf(tmp, "%d", node->key);
    for (int i = 0; i < len; i++)
        buf[row][col + i] = tmp[i];
    
    if (node->left != NULL) {
        buf[row + 1][col - offset / 2] = '/';
        readBST(node->left, buf, row + 2, col - offset, offset/2);
    }
    
    if (node->right != NULL) {
        buf[row + 1][col + offset / 2] = '\\';
        readBST(node->right, buf, row + 2, col + offset, offset/2);
    }
}

void visualizeBST(BSTMap *node){
    char buf[100][200];

    for (int i = 0; i < 100; i++) 
        memset(buf[i], ' ', 200);

    readBST(node, buf, 0, 100, heightBST(node) * 2 + 5);
    for (int i = 0; i < 100; i++){
        buf[i][199] = '\0';

        int empty = 1;
        for (int j = 0; j < 199; j++){
            if (buf[i][j] != ' '){ 
                empty = 0; 
                break; 
            }
        }
    
        if (!empty) 
            printf("%s\n", buf[i]);
    }
}

void readB(BMap *node, char buf[][500], int row, int col, int offset) {
    if (node == NULL) return;
    
    int len = 0;
    char tmp[200];
    tmp[len++] = '|';
    for (int i = 0; i < node->n; i++) {
        int key = node->keys[i];
        if (key < 0) { tmp[len++] = '-'; key = -key; }
        if (key == 0) {
            tmp[len++] = '0';
        } else {
            int s = len;
            while (key > 0) { tmp[len++] = '0' + (key % 10); key /= 10; }
            for (int a = s, b = len - 1; a < b; a++, b--) { char t = tmp[a]; tmp[a] = tmp[b]; tmp[b] = t; }
        }
        tmp[len++] = '|';
    }
    
    int start = col - len / 2;
    for (int i = 0; i < len; i++) buf[row][start + i] = tmp[i];
    
    for (int i = 0; i <= node->n; i++) {
        if (node->children[i] != NULL) {
            int child_col = col - offset/2 + i * offset / node->n;
            readB(node->children[i], buf, row + 1, child_col, offset / (node->n + 1));
        }
    }
}

void visualizeB(BMap *root) {
    char buf[100][500];
    memset(buf, ' ', sizeof(buf));
    
    readB(root, buf, 0, 250, 200);
    
    for (int i = 0; i < 100; i++) {
        buf[i][499] = '\0';
        
        int empty = 1;
        for (int j = 0; j < 499; j++){
            if (buf[i][j] != ' '){
                empty = 0; 
                break; 
            }
        }
        if (!empty) 
            printf("%s\n", buf[i]);
    }
}