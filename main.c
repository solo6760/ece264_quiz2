#include "filetree.h"
#include "helpers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * DO NOT MODIFY
 *
 * Commands (one per line):
 *   ADD <path>   calls addPath(root, path)    and prints the return value
 *   DEL <path>   calls deletePath(root, path) and prints the return value
 *   PRINT        prints the whole tree
 */

#define MAX_LINE_LEN 512

/* Prints node and everything below it, indenting 2 spaces per level. */
static void printTree(const Node *node, int depth) {
    const Node *child;
    int i;
    for (i = 0; i < depth * 2; i++) {
        putchar(' ');
    }
    printf("%s\n", node->name);
    for (child = node->first_child; child != NULL; child = child->next_sibling) {
        printTree(child, depth + 1);
    }
}

/* Removes trailing '\n' and '\r' characters. */
static void strip_newline(char *line) {
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        len--;
        line[len] = '\0';
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", argv[1]);
        return 1;
    }

    Node *root = createTree();
    if (!root) {
        fclose(fp);
        return 1;
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), fp) != NULL) {
        strip_newline(line);
        if (line[0] == '\0') {
            continue;
        }

        if (strncmp(line, "ADD ", 4) == 0) {
            int result = addPath(root, line + 4);
            printf("ADD %s -> %d\n", line + 4, result);
        } else if (strncmp(line, "DEL ", 4) == 0) {
            int result = deletePath(root, line + 4);
            printf("DEL %s -> %d\n", line + 4, result);
        } else if (strcmp(line, "PRINT") == 0) {
            printf("=== Tree ===\n");
            printTree(root, 0);
        } else {
            printf("Unknown command: %s\n", line);
        }
    }

    fclose(fp);
    destroyTree(root);
    return 0;
}
