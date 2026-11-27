#ifndef DUMO_1_H
#define DUMO_1_H

#include <stdio.h>
#include <stdbool.h>
#include "tree_function_1.h"

void DumpGraph(Tree* tree, const char* tag, const char* html_name, const char* start);
void DumpFinish(const char* html_name);

void PrintNode(FILE* dot, int step, int i, Node* n, Node* parent,
               int left_i, int right_i, bool is_leaf, bool is_root);
void PrintNodesRec(FILE* dot, int step, Node* n, Node* parent, bool is_root);
void NumberNodes(Node* n, int* next);
void PrintEdgesRec(FILE* dot, Node* n);

bool EscapeFileToHtml(FILE* out, const char* filename);
void DumpTree(FILE* f, Tree* tree);
void DumpNodeText(FILE* f, Node* n, int depth);

#endif