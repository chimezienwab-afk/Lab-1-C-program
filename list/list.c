// list/list.c
// 
// Description: Implementation of a singly linked list library in C. 
// Supports dynamic heap allocation, arbitrary insertion/deletion, 
// and search functionalities. Designed with O(1) front insertion 
// and O(N) back insertion.
//
// Author: Chimezie Nwabuebo

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "list.h"

node_t * getNode(elem value) {
  node_t *mynode = (node_t *) malloc(sizeof(node_t));
  
  // FIX: Check if malloc failed
  if (mynode == NULL) {
      return NULL; 
  }
  
  mynode->value = value;
  mynode->next = NULL;

  return mynode;
}

list_t *list_alloc() { 
  list_t* mylist = (list_t *) malloc(sizeof(list_t)); 
  
  // FIX: Check if malloc failed
  if (mylist != NULL) {
      mylist->head = NULL;
  }
  
  return mylist;
}

void list_free(list_t *l) {
  if (l == NULL) return;
  node_t* current = l->head;
  node_t* next_node;
  while (current != NULL) {
      next_node = current->next;
      free(current);
      current = next_node;
  }
  free(l);
}

void list_print(list_t *l) {
  if (l == NULL || l->head == NULL) {
      printf("List is empty.\n");
      return;
  }
  node_t* current = l->head;
  while (current != NULL) {
      printf("%d -> ", current->value);
      current = current->next;
  }
  printf("NULL\n");
}

char * listToString(list_t *l) {
  if (l == NULL || l->head == NULL) {
      // Just enough memory for "NULL" and the null terminator '\0'
      char* buf = (char*)malloc(5 * sizeof(char));
      if (buf != NULL) strcpy(buf, "NULL");
      return buf;
  }

  // FIX: Dynamically calculate needed size based on list length!
  // Let's assume a max of 15 characters per number (e.g., "-2147483648->")
  // Plus 5 characters at the end for "NULL\0"
  int num_nodes = list_length(l);
  int required_size = (num_nodes * 15) + 5; 
  
  char* buf = (char *) malloc(sizeof(char) * required_size);
  if (buf == NULL) return NULL; // Safety check
  
  buf[0] = '\0'; 
  char tbuf[15];

  node_t* curr = l->head;
  while (curr != NULL) {
    sprintf(tbuf, "%d->", curr->value);
    strcat(buf, tbuf);
    curr = curr->next;
  }
  strcat(buf, "NULL");
  return buf;
}

int list_length(list_t *l) { 
  if (l == NULL) return 0;
  int count = 0;
  node_t* current = l->head;
  while (current != NULL) {
      count++;
      current = current->next;
  }
  return count;
}

void list_add_to_front(list_t *l, elem value) {
     node_t *cur_node = (node_t *) getNode(value);

     /* Insert to front */
     node_t *head = l->head;  // get head of list

     cur_node->next = head;
     l->head = cur_node;
}

void list_add_to_back(list_t *l, elem value) {
  if (l == NULL) return;
  node_t* new_node = getNode(value);
  
  if (l->head == NULL) {
      l->head = new_node;
      return;
  }
  
  node_t* current = l->head;
  while (current->next != NULL) {
      current = current->next;
  }
  current->next = new_node;
}

void list_add_at_index(list_t *l, elem value, int index) {
  if (l == NULL) return;
  if (index <= 1) {
      list_add_to_front(l, value);
      return;
  }

  node_t* current = l->head;
  int current_idx = 1;

  while (current != NULL && current_idx < index - 1) {
      current = current->next;
      current_idx++;
  }

  if (current == NULL) {
      // FIX: Just call add_to_back directly. No need to malloc and free!
      list_add_to_back(l, value);
  } else {
      // FIX: Only allocate the node once we know we are inserting it here.
      node_t* new_node = getNode(value);
      if (new_node == NULL) return; // Malloc safety check
      
      new_node->next = current->next;
      current->next = new_node;
  }
}

elem list_remove_from_front(list_t *l) { 
  if (l == NULL || l->head == NULL) return -1; 

  node_t* target = l->head;
  elem val = target->value;
  
  l->head = target->next; 
  free(target);           
  return val;
}

elem list_remove_from_back(list_t *l) { 
  if (l == NULL || l->head == NULL) return -1;

  if (l->head->next == NULL) {
      elem val = l->head->value;
      free(l->head);
      l->head = NULL;
      return val;
  }

  node_t* current = l->head;
  while (current->next->next != NULL) {
      current = current->next;
  }

  node_t* target = current->next;
  elem val = target->value;
  current->next = NULL; 
  free(target);
  return val;
}

elem list_remove_at_index(list_t *l, int index) { 
  if (l == NULL || l->head == NULL) return -1;
  if (index <= 1) return list_remove_from_front(l);

  node_t* current = l->head;
  int current_idx = 1;

  while (current->next != NULL && current_idx < index - 1) {
      current = current->next;
      current_idx++;
  }

  if (current->next == NULL) return -1;

  node_t* target = current->next;
  elem val = target->value;
  current->next = target->next; 
  free(target);
  return val;
}

bool list_is_in(list_t *l, elem value) { 
  if (l == NULL) return false;
  node_t* current = l->head;
  while (current != NULL) {
      if (current->value == value) return true;
      current = current->next;
  }
  return false;
}

elem list_get_elem_at(list_t *l, int index) { 
  if (l == NULL) return -1;
  node_t* current = l->head;
  int current_idx = 1; 

  while (current != NULL) {
      if (current_idx == index) return current->value;
      current = current->next;
      current_idx++;
  }
  return -1; 
}

int list_get_index_of(list_t *l, elem value) { 
  if (l == NULL) return -1;
  node_t* current = l->head;
  int current_idx = 1;

  while (current != NULL) {
      if (current->value == value) return current_idx;
      current = current->next;
      current_idx++;
  }
  return -1; 
}
