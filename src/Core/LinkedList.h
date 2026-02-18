// ============================================================================
// LinkedList.h
// ============================================================================
//
// Generic doubly-linked list implementation with dynamic allocation.
// Supports insertion, removal, and traversal operations.
//
// Features:
// - Doubly-linked nodes for bidirectional traversal
// - Foreach macro for convenient iteration
// - Optional custom free functions for complex data types
// - Double pointer disposal to prevent dangling pointers
//
// ============================================================================

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stddef.h>

typedef struct Node Node;

struct Node
{
  Node *back;
  Node *front;
  void *item;
};

typedef struct
{
  Node *head;
  Node *tail;
  size_t size;
} LinkedList;

#define LinkedList_Foreach(_List, _Node) \
  for (Node *_Node = (_List)->head; _Node != NULL; _Node = _Node->front)

// Initializes a new empty LinkedList
//
// Returns: Pointer to new LinkedList, or NULL on allocation failure
LinkedList *LinkedList_Initiate();

// Returns a pointer to a Node in a LinkedList at a specific index
//
// Params:
//   _List  - LinkedList to search
//   _Index - Index of node to retrieve
// Returns: Pointer to Node, or NULL if index does not exist
Node *LinkedList_GetIndex(LinkedList *_List, size_t _Index);

// Inserts a new item into the LinkedList at a specific index
//
// Shifts items after the index to the right.
//
// Params:
//   _List  - LinkedList to insert into
//   _Index - Position to insert at
//   _Item  - Item to insert
// Returns: 0 on success, -1 on failure
int LinkedList_Insert(LinkedList *_List, size_t _Index, void *_Item);

// Appends a new item to the end of the LinkedList
//
// Params:
//   _List - LinkedList to append to
//   _Item - Item to append
// Returns: 0 on success, -1 on failure
int LinkedList_Append(LinkedList *_List, void *_Item);

// Remove a Node from a LinkedList by reference
//
// The Node is disposed when removed, you should never attempt to access it again.
// The stored item is only disposed if free_function is not NULL.
// For basic items, you can use the normal free() function.
// Example: `LinkedList_Remove(list, node, free)`
//
// Params:
//   _List         - LinkedList to remove from
//   _Item         - Node to remove
//   _FreeFunction - Optional function to free the item (can be NULL)
// Returns: 0 on success, -1 on failure
int LinkedList_Remove(LinkedList *_List, Node *_Item, void (*_FreeFunction)(void *));

// Remove a Node from a LinkedList by index
//
// Follows the same behavior as LinkedList_Remove but searches for a Node by index.
//
// Params:
//   _List         - LinkedList to remove from
//   _Index        - Index of node to remove
//   _FreeFunction - Optional function to free the item (can be NULL)
// Returns: 0 on success, -1 on failure
int LinkedList_Pop(LinkedList *_List, size_t _Index, void (*_FreeFunction)(void *));

// Remove all nodes from the LinkedList
//
// Recommended to send a free_function to properly dispose stored items.
// For basic items, you can use the normal free() function.
// Example: `LinkedList_Clear(list, free)`
//
// Params:
//   _List         - LinkedList to clear
//   _FreeFunction - Optional function to free items (can be NULL)
void LinkedList_Clear(LinkedList *_List, void (*_FreeFunction)(void *));

// Dispose entire LinkedList, removing all nodes
//
// Recommended to send a free_function to properly dispose stored items.
// Double pointer is used to prevent dangling pointers, after LinkedList_Dispose
// is called your variable will be set to NULL.
// For basic items, you can use the normal free() function.
// Example: `LinkedList_Dispose(&list, free)`
//
// Params:
//   _List         - Pointer to LinkedList pointer (will be set to NULL)
//   _FreeFunction - Optional function to free items (can be NULL)
void LinkedList_Dispose(LinkedList **_List, void (*_FreeFunction)(void *));

#endif