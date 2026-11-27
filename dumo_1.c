#include "dumo_1.h"
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

void DumpNodeText(FILE* f, Node* n, int depth)
{
    if (!f || !n) return;
    for (int i = 0; i < depth; i++) fputs("    ", f);
    if (!n->left && !n->right)
        fprintf(f, "leaf \"%s\"\n", n->text ? n->text : "NULL");
    else
        fprintf(f, "inner\n");
    DumpNodeText(f, n->left,  depth + 1);
    DumpNodeText(f, n->right, depth + 1);
}

void DumpTree(FILE* f, Tree* tree)
{
    if (!f || !tree) return;
    fprintf(f, "size=%d\n", tree->size);
    if (tree->root) DumpNodeText(f, tree->root, 0);
    fflush(f);
}

bool EscapeFileToHtml(FILE* out, const char* filename)
{
    if (!out || !filename) return false;
    FILE* htread = fopen(filename, "r");
    if (!htread) return false;

    int c;
    while ((c = fgetc(htread)) != EOF) {
        switch (c) {
        case '<': fputs("&lt;",   out); break;
        case '>': fputs("&gt;",   out); break;
        case '&': fputs("&amp;",  out); break;
        case '"': fputs("&quot;", out); break;
        default:  fputc(c, out); break;
        }
    }
    fclose(htread);
    return true;
}

static void EscapeStringToHtml(FILE* out, const char* s)
{
    if (!out) return;
    if (!s) s = "";
    for (; *s; ++s) {
        switch (*s) 
        {
        case '<': fputs("&lt;",   out); break;
        case '>': fputs("&gt;",   out); break;
        case '&': fputs("&amp;",  out); break;
        case '"': fputs("&quot;", out); break;
        default:  fputc(*s, out); break;
        }
    }
}

void PrintNode(FILE* dot, int step, int i, Node* n, Node* parent,
               int left_i, int right_i, bool is_leaf, bool is_root)
{
    (void)step;
    if (!dot || !n) return;

    const char* color = is_root ? "#2650cc" : is_leaf ? "#d81684" : "#40c977";

    fprintf(dot,
        "  n%d [shape=none, margin=0, fontsize=12, label=<\n"
        "  <TABLE BORDER=\"1\" CELLBORDER=\"1\" CELLSPACING=\"0\" "
        "CELLPADDING=\"4\" BGCOLOR=\"%s\">\n",
        i, color);

    if (is_leaf) {
        fprintf(dot, "<TR><TD COLSPAN=\"3\"> <B>");
        EscapeStringToHtml(dot, n->text ? n->text : "NULL");
        fprintf(dot, "</B></TD></TR>\n");
    } else {
        fprintf(dot, "<TR><TD COLSPAN=\"3\">inner: ");
        EscapeStringToHtml(dot, n->text ? n->text : "?");
        fprintf(dot, "</TD></TR>\n");
    }

    fprintf(dot,
        "  <TR>\n"
        "    <TD>p:%p</TD>\n"
        "    <TD BGCOLOR=\"#a5c9e9\"><B>%d</B></TD>\n"
        "    <TD>L:%d R:%d</TD>\n"
        "  </TR>\n</TABLE>>];\n",
        (void*)parent, i, left_i, right_i);
}

void PrintNodesRec(FILE* dot, int step, Node* n, Node* parent, bool is_root)
{
    if (!n) return;
    bool is_leaf = (!n->left && !n->right);
    int left_i   = n->left  ? n->left->status  : -1;
    int right_i  = n->right ? n->right->status : -1;

    PrintNode(dot, step, n->status, n, parent, left_i, right_i, is_leaf, is_root);

    PrintNodesRec(dot, step, n->left,  n, false);
    PrintNodesRec(dot, step, n->right, n, false);
}

void NumberNodes(Node* n, int* next)
{
    if (!n) return;
    n->status = (*next)++;
    NumberNodes(n->left,  next);
    NumberNodes(n->right, next);
}

void PrintEdgesRec(FILE* dot, Node* n){
    if (!n) return;
    if (n->left)
        fprintf(dot,
            "  n%d -> n%d "
            "[color=\"#4a83bd\", penwidth=1.6, label=\"L\"];\n",
            n->status, n->left->status);
    if (n->right)
        fprintf(dot,
            "  n%d -> n%d "
            "[color=\"#c93279\", penwidth=1.6, label=\"R\"];\n",
            n->status, n->right->status);
    PrintEdgesRec(dot, n->left);
    PrintEdgesRec(dot, n->right);
}

void DumpGraph(Tree* tree, const char* tag, const char* html_name, const char* start)
{
    static int step = 0;
    step++;

    if (!tree) return;
    if (!html_name) return;

    char step_txt[128] = {}, dot_name[128] = {}, png_name[128] = {};
    snprintf(step_txt, sizeof step_txt, "step_%02d.txt",  step);
    snprintf(dot_name, sizeof dot_name, "graph_%02d.dot", step);
    snprintf(png_name, sizeof png_name, "%s_%02d.png",
             start ? start : "graph", step);

    FILE* txt = fopen(step_txt, "w");
    if (txt) { DumpTree(txt, tree); fclose(txt); }

    FILE* dot = fopen(dot_name, "w");
    if (!dot) {
        fprintf(stderr, "cannot open %s for writing\n", dot_name);
        return;
    }

    fprintf(dot,
        "digraph G {\n"
        "  rankdir=TB;\n"
        "  bgcolor=\"#8a5b10\";\n"
        "  splines=line;\n"
        "  nodesep=0.6;\n"
        "  ranksep=0.9;\n"
        "  node  [fontname=\"Helvetica\", shape=none, margin=0];\n"
        "  edge  [fontname=\"Helvetica\", arrowhead=vee, arrowsize=1.0,\n"
        "         headclip=true, tailclip=true];\n");
    
    fprintf(dot, "  label=\"");
    EscapeStringToHtml(dot, tag ? tag : "");
    fprintf(dot,
        "\";\n"
        "  labelloc=t;\n"
        "  fontsize=12;\n"
        "  fontcolor=\"#33475b\";\n");
    
    int next = 0;
    NumberNodes(tree->root, &next);
    PrintNodesRec(dot, step, tree->root, NULL, true);
    PrintEdgesRec(dot, tree->root);

    if (tree->root) {
        fprintf(dot,
            "  root [shape=plaintext, fontname=\"Helvetica-Bold\","
            " fontsize=11, label=\"root\"];\n"
            "  root -> n%d [color=\"#ffc107\", penwidth=2.0];\n",
            tree->root->status);
    }

    fprintf(dot, "}\n");
    fclose(dot);

    char cmd[512];
    snprintf(cmd, sizeof cmd, "dot -Tpng \"%s\" -o \"%s\"", dot_name, png_name);
    if (system(cmd) != 0)
        fprintf(stderr, "graphviz 'dot' failed for %s\n", dot_name);

    FILE* html = fopen(html_name, "w");
    if (!html) {
        fprintf(stderr, "cannot open %s for appending\n", html_name);
        return;
    }

    fseek(html, 0, SEEK_END);
    long sz = ftell(html);
    bool need_header = (sz == 0);

    if (need_header) {
        fprintf(html,
            "<!DOCTYPE html>\n<html lang=\"ru\">\n<head>\n"
            "<meta charset=\"utf-8\">\n"
            "<style>\n"
            "  body { margin:0; padding:20px; background:#47839f;\n"
            "         font-family:Helvetica,Arial,sans-serif; color:#fff; }\n"
            "  h1   { text-align:center; font-size:22px; margin:0 0 20px; }\n"
            "  .step { margin:0 auto 30px; text-align:center; max-width:900px; }\n"
            "  .step h2 { font-size:16px; margin:0 0 8px; color:#fff; }\n"
            "  .step img {\n"
            "    display:block; margin:0 auto; max-width:100%%;\n"
            "    border:6px solid #48d29b; border-radius:8px;\n"
            "    background:#fff;\n"
            "  }\n"
            "</style>\n</head>\n<body>\n");
    }

    fprintf(html, "<div class=\"step\">\n  <h2>");
    EscapeStringToHtml(html, tag ? tag : "");
    fprintf(html, "</h2>\n  <pre>");
    EscapeFileToHtml(html, step_txt);
    fprintf(html, "</pre>\n  <img src=\"%s\" alt=\"graph_%02d\">\n</div>\n",
            png_name, step);
    fclose(html);
}

void DumpFinish(const char* html_name)
{
    if (!html_name) return;
    FILE* f = fopen(html_name, "a");
    if (f) { fprintf(f, "</body>\n</html>\n"); fclose(f); }
}