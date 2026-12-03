#ifndef FILETREE_H
#define FILETREE_H

#include <stdbool.h>

/*
 * Node definition and the functions you implement.
 * DO NOT MODIFY
 */

/* Maximum length of one name in a path (including '.' and the extension). */
#define MAX_NAME_LEN 31

/*
 * One node of the file system tree. A node is either a file or a folder.
 *
 * The children of a folder are stored as a singly linked list:
 *   - first_child  points to the first child of this folder.
 *   - next_sibling points to the next node in the SAME parent folder.
 * Children are kept in the order they were added (new children go at the END).
 * A file never has children.
 */
typedef struct Node {
    char *name;                /* Heap-allocated copy of the name (e.g. "hw.c") */
    bool is_file;              /* true for a file, false for a folder */
    struct Node *first_child;  /* Head of this folder's child list (NULL if none) */
    struct Node *next_sibling; /* Next node in the parent's child list (NULL if last) */
} Node;

/**
 * Part 1: Adds the file or folder at path, creating any missing folders.
 * Returns 1 if it was added, 0 if it already existed.
 */
int addPath(Node *dir, const char *path);

/**
 * Part 2: Frees node and everything below it.
 * Returns the number of FILES that were freed.
 */
int free_subtree(Node *node);

/**
 * Part 2: Deletes the file or folder at path and everything below it.
 * Returns the number of FILES deleted (0 if path does not exist).
 */
int deletePath(Node *dir, const char *path);

#endif /* FILETREE_H */
