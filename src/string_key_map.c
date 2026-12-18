#include "string_key_map.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

string_key_map_node_t *string_key_map_create() {
  trie_node_t *root = malloc(sizeof(trie_node_t));

  for (int i = 0; i < MAX_CHARS; i++) {
    root -> next[i] = NULL;
  }
  
  root -> is_leaf = false;
  root -> prefix = 0;
  root -> value_ptr = NULL;

  string_key_map_node_t *mp = malloc(sizeof(string_key_map_node_t));
  mp -> root = root;

  return mp;
}

int string_key_map_insert(string_key_map_node_t *mp, const char *key, void *value_ptr) {
  if (mp -> root == NULL) {
    return -1;
  }

  trie_node_t *node = mp -> root;

  for (int i = 0; i < strlen(key); i++) {
    node -> prefix++;
    if (!node -> next[key[i]]) {
      node -> next[key[i]] = malloc(sizeof(trie_node_t));
    }
    node = node -> next[key[i]];
  }

  node -> is_leaf = true;
  node -> prefix++;
  node -> value_ptr = value_ptr;

  return 0;
}

void *string_key_map_find(string_key_map_node_t *mp, const char *key) {
  if (mp -> root == NULL) {
    return NULL;
  }

  trie_node_t *node = mp -> root;

  for (int i = 0; i < strlen(key); i++) {
    node = node -> next[key[i]];

    if (node == NULL) {
      return NULL;
    }
  }

  if (node -> is_leaf) {
    return node -> value_ptr;
  }

  return NULL;
}

int string_key_map_delete(string_key_map_node_t *root, const char *key) {
  trie_node_t *node = root -> root;
  trie_node_t *temp = NULL;
  
  for (int i = 0; i < strlen(key); i++) {
    if (node == NULL) {
      return -1;
    }

    node -> prefix--;
    
    if (node -> prefix == 0) {
      node -> value_ptr = NULL;
      free(node);
      return 0;
    }

    temp = node -> next[key[i]]; 

    node = temp;
  }

  if (node == NULL) {
    return -1;
  }

  node -> prefix--;
  node -> value_ptr = NULL;
  
  if (node -> prefix == 0) {
    free(node);
  }

  return 0;
}