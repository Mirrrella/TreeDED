#ifndef TREE_FUNCTION_H
#define TREE_FUNCTION_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_LEAVES 100

enum Error {
    OK = 0,
    FILE_NULL,
    PROBLEM_WITH_MEMMORY,
    TREE_DISCREATION,
    NULL_INSIDE,
    UNFINISHED_CLEANING
};

typedef struct Node {
    char* text; 
    int status;             
    struct Node* left;
    struct Node* right;
    struct Node* parent;
} Node;

typedef struct Tree {
    int   size;
    Node* root;
} Tree;

Node* CreateTreePart(void);
Node* MakeInner(Node* left, Node* right);
void CreateNet(Tree* tree, Node** nodes_in, int n);
int   FreeTreePart(Node* node);
int   TreeFree(Tree* t);
bool  VerificationTree(Tree* tree, Node* node);
void  PrintPreorderWithLeaves(Node* node);
Node* MakeLeaf(const char* text);
#endif
