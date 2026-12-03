#ifndef HELPERS_H
#define HELPERS_H

#include "filetree.h"

/*
 * Provided helper functions. Use these in your filetree.c.
 * They are implemented in helpers.c.
 * DO NOT MODIFY
 */

/* ========================================================================= */
/* Path helpers: these do all of the string parsing for you                  */
/* ========================================================================= */
/*
 * A path always starts with '/', never ends with '/', and names are
 * separated by a single '/'. Example: "/docs/hw/main.c"
 */

/**
 * Copies the first name in path into out.
 * out must have room for MAX_NAME_LEN + 1 characters.
 *   get_first_name("/docs/hw/main.c", out) -> out = "docs"
 *   get_first_name("/main.c", out)         -> out = "main.c"
 */
void get_first_name(const char *path, char *out);

/**
 * Returns the rest of path after its first name.
 * The result points INTO path (nothing is allocated, nothing to free).
 *   get_rest_path("/docs/hw/main.c") -> "/hw/main.c"
 *   get_rest_path("/main.c")         -> ""
 */
const char *get_rest_path(const char *path);

/**
 * Returns true if path is the empty string "".
 *   is_empty_path("")        -> true
 *   is_empty_path("/main.c") -> false
 */
bool is_empty_path(const char *path);

/**
 * Returns true if name has an extension (contains '.'), i.e. it names a file.
 *   has_extension("hw.c") -> true
 *   has_extension("docs") -> false
 * create_node() already uses this to set is_file, so you will probably not
 * need to call it yourself.
 */
bool has_extension(const char *name);

/* ========================================================================= */
/* Node helpers: these do all of the linked-list work for you                */
/* ========================================================================= */

/**
 * Allocates a new node named name and returns it.
 *   - name is copied into newly allocated memory (node->name).
 *   - is_file is set from the name (true if it has an extension).
 *   - first_child and next_sibling are set to NULL.
 * The node is NOT attached to the tree yet: use append_child() for that.
 * Returns NULL only if malloc fails.
 *
 * Each node is TWO heap blocks: the node itself and node->name.
 * Whoever frees the node must free both.
 */
Node *create_node(const char *name);

/**
 * Returns the child of dir whose name is exactly name,
 * or NULL if dir has no child with that name.
 */
Node *find_child(const Node *dir, const char *name);

/**
 * Attaches child at the END of dir's child list.
 */
void append_child(Node *dir, Node *child);

/**
 * Detaches child from dir's child list. child must be a child of dir.
 * This only unlinks the node: it does NOT free anything.
 * After the call, child->next_sibling is NULL, and child (with everything
 * below it) is a separate tree that is no longer reachable from dir.
 */
void remove_child(Node *dir, Node *child);

/* ========================================================================= */
/* Tree setup: used by main.c                                                */
/* ========================================================================= */

/**
 * Creates an empty tree: a single root folder named "/".
 */
Node *createTree(void);

/**
 * Frees the whole tree, including the root, by calling YOUR free_subtree().
 */
void destroyTree(Node *root);

#endif /* HELPERS_H */
