#include "tree_function_1.h"
#include "dumo_1.h"
#include "akkinator_1.h"

int main(void)
{
    Tree tree = {0};
    int   nleaves = 0;

    if (ReadAkinatorDB(&tree, "base.txt") != 0) 
    {
        Node* leaves[MAX_LEAVES] = {};
        int nleaves = 0;
        
        leaves[nleaves++] = MakeLeaf("The Theatre of Absurd");
        FILE *data = fopen("base.txt", "r");
        if (data) {
        char buffer[256] = {};
        while (nleaves < MAX_LEAVES && fscanf(data, "%255s", buffer) == 1)
            leaves[nleaves++] = MakeLeaf(buffer);
            fclose(data);
        }
        else{
        data = fopen("base.txt", "w");
         if (data) {
                fprintf(data, "cat\ndog\nparrot\n");
                fclose(data);
            }
            leaves[nleaves++] = MakeLeaf("cat");
            leaves[nleaves++] = MakeLeaf("dog");
            leaves[nleaves++] = MakeLeaf("parrot");
        }
        CreateNet(&tree, leaves, nleaves);
    }


    printf("Preorder: ");
    PrintPreorderWithLeaves(tree.root);
    printf("\n");
    PlayAkinator(&tree);

    if (VerificationTree(&tree, tree.root))
        printf("Verification is OK\n"); 
    else
        printf("Verification FAILED\n");

    if (SaveAkinatorDB(&tree, "base.txt") != 0) {
        TreeFree(&tree);
        return FILE_NULL;
    }

    DumpGraph(&tree, "Tree", "tree_visual.html", "graph");
    DumpFinish("tree_visual.html");
     
    TreeFree(&tree);
    return 0;
}
