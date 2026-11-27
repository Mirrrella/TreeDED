#ifndef AKKINATOR_1_H
#define AKKINATOR_1_H

#include "tree_function_1.h"
#include "dumo_1.h"
#include <stdio.h>
#include <stdbool.h>

Node* ReadPreorderNode(FILE* filename, Node* parent, Tree* tree);
int ReadAkinatorDB(Tree* tree, const char* filename);;
int   SaveAkinatorDB(Tree* tree, const char* filename);
Tree*  PlayAkinator(Tree* tree);

#endif
