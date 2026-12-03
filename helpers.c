#include "helpers.h"
#include <stdlib.h>
#include <string.h>

/*
 * Provided helper functions.
 * DO NOT MODIFY
 */

/* ========================================================================= */
/* Path helpers                                                              */
/* ========================================================================= */

void get_first_name(const char *path, char *out) {
  int len = 0;
  if (*path == '/') {
    path++;
  }
  while (path[len] != '\0' && path[len] != '/' && len < MAX_NAME_LEN) {
    out[len] = path[len];
    len++;
  }
  out[len] = '\0';
}

const char *get_rest_path(const char *path) {
  if (*path == '/') {
    path++;
  }
  while (*path != '\0' && *path != '/') {
    path++;
  }
  /* Now points at the '/' before the next name, or at the final '\0'. */
  return path;
}

bool is_empty_path(const char *path) {
  return path == NULL || path[0] == '\0';
}

bool has_extension(const char *name) {
  return strchr(name, '.') != NULL;
}

/* ========================================================================= */
/* Node helpers                                                              */
/* ========================================================================= */

Node *create_node(const char *name) {
  Node *node = malloc(sizeof(Node));
  if (node == NULL) {
    return NULL;
  }
  /* +1 for the '\0' at the end of the string */
  node->name = malloc(strlen(name) + 1);
  if (node->name == NULL) {
    free(node);
    return NULL;
  }
  strcpy(node->name, name);
  node->is_file = has_extension(name);
  node->first_child = NULL;
  node->next_sibling = NULL;
  return node;
}

Node *find_child(const Node *dir, const char *name) {
  Node *child = dir->first_child;
  while (child != NULL) {
    if (strcmp(child->name, name) == 0) {
      return child;
    }
    child = child->next_sibling;
  }
  return NULL;
}

void append_child(Node *dir, Node *child) {
  Node *last;
  child->next_sibling = NULL;
  if (dir->first_child == NULL) {
    dir->first_child = child;
    return;
  }
  last = dir->first_child;
  while (last->next_sibling != NULL) {
    last = last->next_sibling;
  }
  last->next_sibling = child;
}

void remove_child(Node *dir, Node *child) {
  Node *prev;
  if (dir->first_child == child) {
    dir->first_child = child->next_sibling;
  } else {
    prev = dir->first_child;
    while (prev != NULL && prev->next_sibling != child) {
      prev = prev->next_sibling;
    }
    if (prev == NULL) {
      return; /* child is not in dir's list */
    }
    prev->next_sibling = child->next_sibling;
  }
  child->next_sibling = NULL;
}

/* ========================================================================= */
/* Tree setup                                                                */
/* ========================================================================= */

Node *createTree(void) {
  return create_node("/");
}

void destroyTree(Node *root) {
  if (root != NULL) {
    (void)free_subtree(root);
  }
}
