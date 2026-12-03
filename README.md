# Take Home Programming Test 2: File System Tree

## Overview

Operating systems organize files and folders in a tree. In this assignment, you’ll use dynamically allocated nodes to build a small file system tree. In Part 1, you’ll add files and folders by specifying their paths. In Part 2, you’ll delete files and folders and free the memory for each node you remove.

You will implement **three functions** in `filetree.c`:

| Function | Part | What it does |
|---|---|---|
| `addPath` | 1 | Adds a file or folder, creating missing folders along the way |
| `free_subtree` | 2 | Frees a node and everything below it, and counts the files it freed |
| `deletePath` | 2 | Finds a file or folder, detaches it from the tree, and frees it |

Helper functions related to parsing strings and handling linked-list is provided. Please read these functions in `helpers.c` and use these functions to implement the above three functions.

---

## Release and due date

- Release: Dec. 2 9pm
- **Due: Dec. 4 9pm**
- Note: There is no extension for this take-home test, you will have 48 hours from the release time to submit your solution.

---

## Paths and Names

As explained above, folders and files are organized as a tree structure that starts from the root folder `/`. A folder can have 0 or more children. It can have both folders and files as its children. However, files cannot have any children.

A **path** describes where a file or folder lives, starting from the root folder `/`.

```
/docs/hw/main.c
```

This path describes that a file `main.c` is a child of a folder `hw`, and the folder `hw` is a child of `docs`. The `docs` folder is a child of the root node `/`.

Every path follows these rules:

- A path always **starts** with `/` and **ends** with a name. (i.e. /docs, /docs/main.c)
- Names are separated by a single `/` (no `//`).

Every **name** follows these rules:

- A **folder** name uses only lowercase letters `a`-`z` (e.g. `docs`, `hw`) and never has an extension.
- A **file** name is a lowercase name, followed by a `.`, and a lowercase extension (e.g. `main.c`, `report.pdf`).
- So a name with an extension is always a file, and a name without one is always a folder.
- Files cannot include any other files or folders. Therefore, files only appear at the last of a path.
- A name is at most `MAX_NAME_LEN` (31) characters, including the `.` and the extension.
- Only valid paths that follow these rules will be used to validate the functionality. 


---

## Data Structures (`filetree.h`)

```c
typedef struct Node {
    char *name;                /* Heap-allocated copy of the name (e.g. "hw.c") */
    bool is_file;              /* true for a file, false for a folder */
    struct Node *first_child;  /* Head of this folder's child list (NULL if none) */
    struct Node *next_sibling; /* Next node in the parent's child list (NULL if last) */
} Node;
```

#### Field Descriptions:
- **`name`** (`char *`):
  The node's own copy of its name, allocated with `malloc`. Every node owns its name, so the name must be freed when the node is freed.
- **`is_file`** (`bool`):
  `true` if the node is a file, `false` if it is a folder.
- **`first_child`** (`Node *`):
  The first child of this folder, or `NULL` if the folder is empty. Files never have children.
- **`next_sibling`** (`Node *`):
  The next child of the **same parent** folder, or `NULL` if this is the last child.

#### How children are stored

A folder does not store an array of children. It stores only `first_child`, and the children are linked to each other through `next_sibling`. So **each folder's children form a singly linked list**.

For example, after adding `/docs/hw.c`, `/docs/notes`, and `/src/main.c`:

```
          "/"  (root)
           |
       first_child
           v
        "docs" --------next_sibling---------> "src"
           |                                    |
       first_child                         first_child
           v                                    v
        "hw.c" --next_sibling--> "notes"     "main.c"
```

To visit every child of a folder, start at `first_child` and keep following `next_sibling` until you reach `NULL`.

**Children are kept in the order they were added.** A new child always goes at the **end** of its parent's list (`append_child` does this for you).

#### The root

The tree always has a root folder named `"/"`, created by the provided `createTree()`. Every path starts from the root, so `/docs` is a child of the root.


---

## Part 1: Adding Files and Folders (`addPath`) to the tree

### Objective
Add the file or folder to tree according to the given path, creating any folders along the path that do not exist yet.

### What to implement
```c
int addPath(Node *dir, const char *path);
```

`addPath` creates a new file or folder respect to the given path `dir`. For example, `addPath(A node for "/docs/main/", "/ece/abc.c")` should create a file at `/docs/main/ece/abc.c`.

### Rules & Specification
1. Take the first name of the path and look for it among `dir`'s children.
2. If it does **not** exist, create it and attach it at the end of `dir`'s child list.
3. **Base case:** If that was the last name in the path, return:
   - `1` if you just created it.
   - `0` if it already existed. In that case, the tree must not change.
4. **Recursive step:** Otherwise, continue from that child with the rest of the path.
5. A path without an extension adds an **empty folder**, e.g. `addPath(root, "/photos")`.

*(Hint: `get_first_name`, `find_child`, `create_node`, `append_child`, `get_rest_path`, and `is_empty_path` are all you need.)*

### Example

If these are executed sequentially, each will result:

```
ADD /docs/hw.c -> return 1     (creates folder "docs", then file "hw.c")
ADD /docs/notes -> return 1    (creates empty folder "notes" inside "docs")
ADD /docs/hw.c -> return 0     (already exists, nothing changes)
ADD /docs -> return 0          (already exists, nothing changes)
```

---

## Part 2: Deleting Files and Folders (`free_subtree`, `deletePath`)

### Objective
Delete the file or folder from a path. Deleting a folder deletes everything inside it. Every deleted node must be freed.

### What to implement
```c
int free_subtree(Node *node);
int deletePath(Node *dir, const char *path);
```

`deletePath` should find the target node and remove it from its parent. Then, `free_subtree` should free all nodes below it since all of them should be removed.

### `deletePath`: Rules & Specification
1. Follow the path one name at a time, the same way as in `addPath`.
2. If any name along the path does not exist, return `0`. The tree must not change.
3. When you reach the node named by the path:
   - First detach it from its parent with `remove_child`.
   - Then free it with `free_subtree`.
4. **Return value:** the number of **files** that were deleted.
   - Deleting a file returns `1`.
   - Deleting a folder returns the number of files anywhere inside it.
   - Deleting an empty folder returns `0` (the folder is still deleted).

### `free_subtree`: Rules & Specification
1. **Base case:** If `node` is `NULL`, return `0`.
2. **Recursive step:** Free every child of `node` (and everything below each child) with recursive calls.
3. Free `node->name`, then free `node` itself.
4. **Return value:** the number of **files** freed, including `node` itself if it is a file. Folders are **not** counted.

> **Hint:** When you walk through the children, save `child->next_sibling` **before** you free `child`.

### Example

If these are executed sequentially, each will result:

```
ADD /proj/src/main.c -> 1
ADD /proj/src/list.c -> 1
ADD /proj/docs -> 1
ADD /proj/readme.md -> 1
DEL /proj/src -> 2      (main.c and list.c)
DEL /proj/docs -> 0     (empty folder: deleted, but no files)
DEL /proj/nothing.c -> 0
DEL /proj -> 1          (readme.md)
```

---

## Provided Helper Functions (`helpers.h`)

These are implemented in `helpers.c` (DO NOT MODIFY!!). These functions will ease your programming! Read `helpers.h` before you start.

### Path helpers

These helper functions parse the strings(paths).

| Call | Result |
|---|---|
| `get_first_name("/docs/hw/main.c", out)` | `out` = `"docs"` |
| `get_first_name("/main.c", out)` | `out` = `"main.c"` |
| `get_rest_path("/docs/hw/main.c")` | `"/hw/main.c"` |
| `get_rest_path("/main.c")` | `""` |
| `is_empty_path("")` | `true` |
| `is_empty_path("/main.c")` | `false` |

- `out` must be a buffer with room for `MAX_NAME_LEN + 1` characters: `char name[MAX_NAME_LEN + 1];`
- `get_rest_path` returns a pointer **into** the original string. Nothing is allocated, so there is nothing to free.
- The rest of a path is again a path in the same format (it starts with `/`), or `""` when no names are left. This makes it natural to process a path **recursively**, one name at a time.

### Linked-List helpers

These helper functions generate and handle linked-list. 

| Function | What it does |
|---|---|
| `Node *create_node(const char *name)` | Creates a new node and initializes all fields. It initializes the name with the given name and sets other pointers to NULL. Please note that the generated node is not a part of any tree and you must insert it into a tree. |
| `Node *find_child(const Node *dir, const char *name)` | If there exists a node with `name` in the child list of the Node `dir`, this function returns the child. If it does not exist, it returns `NULL`. |
| `void append_child(Node *dir, Node *child)` | Adds a given node to the end of `dir`'s child list. |
| `void remove_child(Node *dir, Node *child)` | Deletes the `child` from `dir`'s child list. It does **not** free anything, so remember to free the deleted node. |

> **Hint:** `create_node` calls `malloc` twice: once for the node and once for `node->name`. Remember this when you free a node.

---
## Test Driver and Output Format (`main.c`)

`main.c` reads a command file and runs each line on one tree:

| Command | Action |
|---|---|
| `ADD <path>` | calls `addPath(root, path)` and prints `ADD <path> -> <return value>` |
| `DEL <path>` | calls `deletePath(root, path)` and prints `DEL <path> -> <return value>` |
| `PRINT` | prints `=== Tree ===` and then the whole tree |

The tree is printed one name per line, starting with the root `/`. Each level is indented by 2 more spaces than its parent, and children are printed in list order:

```
=== Tree ===
/
  docs
    hw.c
    notes
  src
    main.c
```

At the end of the program, `main.c` calls `destroyTree` to free the whole tree.

---

## Files Provided

- `filetree.h` - `Node` struct and prototypes of the functions you implement (DO NOT MODIFY)
- `helpers.h`, `helpers.c` - Provided helper functions (DO NOT MODIFY)
- `filetree.c` - Your implementation goes here
- `main.c` - Test driver (DO NOT MODIFY)
- `inputs/` - Test command files
- `expected/` - Expected output for each test

Tests 1-5 use only `ADD` and `PRINT` (Part 1). Tests 6-10 also use `DEL` (Part 2).

---

## Building and Testing

```bash
# Compile
gcc -std=c99 -g -Wall -Wshadow --pedantic -Wvla -Werror main.c filetree.c helpers.c -o filetree

# Run with an input file
./filetree inputs/input_1.txt

# Compare output with expected
./filetree inputs/input_1.txt > output.txt
diff output.txt expected/expected_1.txt

# Check for memory errors and leaks
valgrind --leak-check=full ./filetree inputs/input_10.txt
```

The starter `filetree.c` compiles as given, so you can build and test as you go. Valgrind reports leaks on every test until `free_subtree` is implemented, because `destroyTree` depends on it. A clean Valgrind run ends with:

```
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts
```

---

## Submission & Grading

Submit only `filetree.c` to Gradescope.

- **File submission:** 10%
- **Compilation without warnings:** 10%
- **Part 1 Correctness (`addPath`):** 35%
- **Part 2 Correctness (`free_subtree`, `deletePath`):** 35%
- **Memory Safety (Valgrind: no leaks, no invalid reads/writes):** 10%
# ece264_quiz2
#   e c e 2 6 4 _ q u i z 2  
 # ece264_quiz2
#   e c e 2 6 4 _ q u i z 2  
 