#include "tree_function_1.h"

Node* CreateTreePart(void) {
    Node* node = (Node*)calloc(1, sizeof(Node));
    if (!node) return NULL;
    node->status = 1;             
    return node;
}

int FreeTreePart(Node* node) {
    if (!node) return NULL_INSIDE;
    FreeTreePart(node->left);
    FreeTreePart(node->right);
    free(node->text); 
    free(node);
    return 0;
}

int TreeFree(Tree* tree) {
    if (!tree) return UNFINISHED_CLEANING;
    FreeTreePart(tree->root);
    tree->root = NULL;
    tree->size = 0;
    return 0;
}

bool VerificationTree(Tree* tree, Node* node) 
{
    if (!tree) {
        printf("NULL_INSIDE\n");
        return false;
    }
    if (node) {
        return true;
    }
    return VerificationTree(tree, node->left) && VerificationTree(tree, node->right);
}

void PrintPreorderWithLeaves(Node* node) {
    if (!node) return;
    if (!node->left && !node->right) {
           printf("(\"%s\" () ())", node->text);
        return;
    }
    printf("(");
    PrintPreorderWithLeaves(node->left);
    PrintPreorderWithLeaves(node->right);
    printf(")");
}

Node* MakeInner(Node* left, Node* right) {
    Node* p = CreateTreePart();
    if (!p) { printf("PROBLEM_WITH_MEMMORY\n"); return NULL; }
    p->left   = left;
    p->right  = right;
    left->parent  = p;
    right->parent = p;
    return p;
}

void CreateNet(Tree* tree, Node** nodes_in, int n){
    if (!tree) return;

    if (n == 0) { tree->root = NULL; tree->size = 0; return; }

    int total_leaves = n;

    Node** nodes = (Node**)malloc(n * sizeof(Node*));
    if (!nodes) return;

    for (int i = 0; i < n; i++) nodes[i] = nodes_in[i];

    while (n > 1) {
        Node* a = nodes[0];
        for (int i = 0; i < n - 1; i++) nodes[i] = nodes[i + 1];
        n--;

        Node* b = nodes[0];
        for (int i = 0; i < n - 1; i++) nodes[i] = nodes[i + 1];
        n--;

        Node* p = MakeInner(a, b);
        if (!p) { free(nodes); return; }
        nodes[n++] = p;
    }

    tree->root = nodes[0];
    tree->size = 2 * total_leaves - 1;
    free(nodes);
}

Node* MakeLeaf(const char* text) {
    Node* n = CreateTreePart();
    if (!n) return NULL;
    n->text = strdup(text);
    return n;
}

