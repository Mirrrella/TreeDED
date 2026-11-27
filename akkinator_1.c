#include "dumo_1.h"
#include "akkinator_1.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define MAX_TEXT_LEN 256



void SkipSpaces(FILE* filename) {
    char ch = 0;
    while ((ch = fgetc(filename)) != EOF && isspace((unsigned char)ch)) {
    }
    if (ch != EOF) {
        ungetc(ch, filename);
        //противоположность функции getc, которая считывает символ из потока
    }
}

Node* ReadPreorderNode(FILE* filename, Node* parent, Tree* tree) {
    SkipSpaces(filename);
    char ch = fgetc(filename);
    if (ch != '(') return NULL;

    SkipSpaces(filename);
    ch = fgetc(filename);

    if (ch == ')') {
        return NULL;
    }
    if (ch != '"') return NULL;

    char buffer[MAX_TEXT_LEN] = {0};
    int i = 0;
    while ((ch = fgetc(filename)) != EOF && ch != '"' && i < MAX_TEXT_LEN - 1) {
        buffer[i++] = ch;
    }
    buffer[i] = '\0';

    Node* node = CreateTreePart();
    if (!node) return NULL;
    node->text   = strdup(buffer);
    node->parent = parent;
    tree->size++;

    int size_before   = tree->size;

    node->left  = ReadPreorderNode(filename, node, tree);
    node->right = ReadPreorderNode(filename, node, tree);

    if (!node->left || !node->right) {
        if (node->left)  FreeTreePart(node->left);
        if (node->right) FreeTreePart(node->right);
        node->left = node->right = NULL;
    }
    SkipSpaces(filename);
    if (fgetc(filename) != ')') {
        FreeTreePart(node);
        tree->size = size_before - 1;
        return NULL;
    }
    return node;
}

int ReadAkinatorDB(Tree* tree, const char* filename){
    if (!tree || !filename) return NULL_INSIDE;
    FILE* fp = fopen(filename, "r");
    if (!fp) return FILE_NULL;

    tree->size = 0;
    tree->root = ReadPreorderNode(fp, NULL, tree);

    fclose(fp);
    if (tree->root != NULL) return 0;
    return NULL_INSIDE;
}

void WritePreorderNode(FILE* fp, Node* node, int depth) {
    if (!node) {
        fprintf(fp, "()");
        return;
    }

    fprintf(fp, "(\"%s\" ", node->text ? node->text : "");

    if (!node->left && !node->right) {
        fprintf(fp, "() ())");
        return;
    }

    fprintf(fp, "\n");
    for (int i = 0; i < depth + 1; i++) fprintf(fp, "    ");
    WritePreorderNode(fp, node->left, depth + 1);

    fprintf(fp, "\n");
    for (int i = 0; i < depth + 1; i++) fprintf(fp, "    ");
    WritePreorderNode(fp, node->right, depth + 1);

    fprintf(fp, "\n");
    for (int i = 0; i < depth; i++) fprintf(fp, "    ");
    fprintf(fp, ")");
}

int SaveAkinatorDB(Tree* tree, const char* filename) {
    if (!tree || !tree->root) return NULL_INSIDE;
    FILE* fp = fopen(filename, "w");
    if (!fp) return FILE_NULL;

    WritePreorderNode(fp, tree->root, 0);
    fprintf(fp, "\n");

    fclose(fp);
    return 0;
}

void GetLine(char* buf, int size) {
    //stdin - промежуточный буфер в оперативной памяти, который считаывает из консоли вводимый строчный тип
    if (fgets(buf, size, stdin)) {
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}


Tree* PlayAkinator(Tree* tree) {
    if (!tree || !tree->root) return NULL;
    Node* curr = tree->root;
    char ans[MAX_TEXT_LEN] = {0};

    while (curr->left && curr->right) {
        printf("%s (yes/no): ", curr->text ? curr->text : "No question");
        GetLine(ans, sizeof(ans));
        if (strcmp(ans, "yes") == 0 || strcmp(ans, "да") == 0) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }

        if (!curr || ((curr->left != NULL) != (curr->right != NULL))) {
            printf("Tree is broken (inner node without both children).\n");
            return tree;
        }
    }

    const char* curr_text = curr->text ? curr->text : "";
    printf("Is it %s? (yes/no): ", curr_text);
    GetLine(ans, sizeof(ans));

    if (strcmp(ans, "yes") == 0 || strcmp(ans, "y") == 0 || strcmp(ans, "да") == 0) {
        printf("I guessed it!\n");
    } else {
        char new_obj[MAX_TEXT_LEN] = {0};
        char diff_q[MAX_TEXT_LEN]  = {0};

        printf("Who or what was it? ");
        GetLine(new_obj, sizeof(new_obj));

        printf("What distinguishes '%s' from '%s'? (Question where answer for '%s' is YES): ",
               new_obj, curr_text, new_obj);
        GetLine(diff_q, sizeof(diff_q));


        Node* yes_node = CreateTreePart();
        yes_node->text   = strdup(new_obj);
        yes_node->parent = curr;


        Node* no_node = CreateTreePart();
        no_node->text   = strdup(curr_text);
        no_node->parent = curr;

        free(curr->text);
        curr->text  = strdup(diff_q);
        curr->left  = yes_node;
        curr->right = no_node;

        tree->size += 2;
        printf("Added to the database!\n");

    }
    return tree;

}
