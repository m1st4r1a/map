#ifndef MAP_H
#define MAP_H

#define T 2

typedef struct BSTMap {
    int key;
    int dec;
    char *str;
    struct BSTMap *left;
    struct BSTMap *right;
} BSTMap;

void insBST(BSTMap *node, int key, char type, int dec, char *str);
void searchBST(BSTMap *node, int key);
BSTMap* deleteBST(BSTMap *node, int key, BSTMap *need);
void printBST(BSTMap *node);

typedef struct BMap {
    int keys[2*T];
    int dec[2*T];
    char *str[2*T];
    struct BMap *children[2*T+1];
    int n;
} BMap;

void split(BMap *node, int i);
void insB(BMap *node, int key, char type, int dec, char *str);
void searchB(BMap *node, int key);
char deleteB(BMap *node, int key);
void printB(BMap *node);


typedef enum {
     BLACK, 
     RED 
} Color;

typedef struct RBMap {
    int key;
    int dec;
    char *str;
    struct RBMap *left;
    struct RBMap *right;
    
    Color color;
    struct RBMap *parent;
} RBMap;

void insRB(RBMap *node, int key, char type, int dec, char *str);
void restitutiodelRB(RBMap *parent, char side);
void deleteRB(RBMap *node, int key);

int heightBST(BSTMap *node);
int heightB(BMap *node);

void visualizeBST(BSTMap *node);
void visualizeB(BMap *root);

#endif