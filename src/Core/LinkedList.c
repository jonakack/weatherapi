// ============================================================================
// linked_list.c
// ============================================================================
//
// Copyright (c) 2025 Lintech AB
// All rights reserved.
//
// ============================================================================
//
// Implementation of doubly-linked list
//
// ============================================================================
#include "LinkedList.h"
#include <stdio.h>
#include <stdlib.h>

LinkedList *LinkedList_Initiate()
{
  LinkedList *newList =
      calloc(1, sizeof(LinkedList)); // zeroed allocation, just what we need //
  if (!newList)
  {
    printf("[LinkedList] Allocation error in LinkedList_Initiate\n");
    return NULL;
  }
  return newList;
}

Node *LinkedList_GetIndex(LinkedList *_List, size_t _Index)
{
  if (_List == NULL || _Index >= _List->size)
    return NULL;

  size_t pos = 0;
  Node *currentNode = NULL;

  if (_Index <= _List->size / 2)
  { // Search forward from head
    currentNode = _List->head;
    while (pos < _Index)
    {
      currentNode = currentNode->front;
      pos++;
    }
  }
  else
  {
    // Search backward from tail
    currentNode = _List->tail;
    pos = _List->size - 1;
    while (pos > _Index)
    {
      currentNode = currentNode->back;
      pos--;
    }
  }
  return currentNode;
}
// Append item to end of list
//
// O(1) operation thanks to tail pointer.
//
// Algorithm:
// 1. Allocate new node
// 2. If list is empty, set as both head and tail
// 3. Otherwise, link to current tail and update tail pointer
// 4. Increment size

int LinkedList_Append(LinkedList *_List, void *_Item)
{
  if (_List == NULL)
    return 1;
  // Allocate and zero-initialize new node
  Node *newNode = calloc(1, sizeof(Node));
  if (newNode == NULL)
    return 1;

  newNode->item = _Item;
  _List->size++;

  if (_List->tail == NULL)
  {
    _List->head = newNode;
  }
  else
  {
    newNode->back = _List->tail;
    _List->tail->front = newNode;
  }
  // Update tail to new node
  _List->tail = newNode;

  return 0;
}
// Inserts item at specific index
//
// Inserts BEFORE the node at index, shifting existing nodes right.
//
// Special cases:
// - index >= size: Falls back to append
// - index == 0: Inserts at head
//
// Algorithm:
// 1. Gets target node at index
// 2. Initiates new node
// 3. Links new node between target->back and target
// 4. Updates head if inserting at position 0

int LinkedList_Insert(LinkedList *_List, size_t _Index, void *_Item)
{
  if (_List == NULL)
    return 1;
  if (_Index >= _List->size)
    return LinkedList_Append(_List, _Item); /* append fallback */
  Node *target = LinkedList_GetIndex(_List, _Index);
  if (target == NULL)
    return 1;

  Node *newNode = calloc(1, sizeof(Node));
  if (newNode == NULL)
    return 1;

  newNode->item = _Item;
  _List->size++;
  // Link new node into chain
  newNode->back = target->back;
  newNode->front = target;

  if (target->back != NULL)
  {
    target->back->front = newNode;
  }
  else
  {
    _List->head = newNode;
  }
  target->back = newNode;

  return 0;
}

int LinkedList_Remove(LinkedList *_List, Node *_Item, void (*_FreeFunction)(void *))
{
  if (_List == NULL || _Item == NULL)
    return 1;

  Node *back = _Item->back;
  Node *front = _Item->front;

  // Unlink from chain
  if (back != NULL)
  {
    back->front = front;
  }
  else
  {
    _List->head = front;
  }

  if (front != NULL)
  {
    front->back = back;
  }
  else
  {
    _List->tail = back;
  }

  _List->size--;

  _Item->back = NULL;
  _Item->front = NULL;

  if (_FreeFunction != NULL)
  {
    _FreeFunction(_Item->item);
  }

  free(_Item);

  return 0;
}

int LinkedList_Pop(LinkedList *_List, size_t _Index, void (*_FreeFunction)(void *))
{
  Node *item = LinkedList_GetIndex(_List, _Index);
  if (item == NULL)
    return 1;
  return LinkedList_Remove(_List, item, _FreeFunction);
}

void LinkedList_Clear(LinkedList *_List, void (*_FreeFunction)(void *))
{
  if (_List == NULL)
    return;
  Node *currentNode = _List->head;
  while (currentNode)
  {
    Node *next = currentNode->front;
    if (_FreeFunction != NULL)
    {
      _FreeFunction(currentNode->item);
    }
    free(currentNode);
    // Moves to next node (using saved pointer)
    currentNode = next;
  }

  _List->head = NULL;
  _List->tail = NULL;
  _List->size = 0;
}
void LinkedList_Dispose(LinkedList **_List, void (*_FreeFunction)(void *))
{
  LinkedList_Clear(*_List, _FreeFunction);
  free(*_List);
  *_List = NULL;
}