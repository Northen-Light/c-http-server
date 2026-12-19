#ifndef STRK_MAP_H
#define STRK_MAP_H

#include <stdbool.h>
#include <stdint.h>

#define MAX_CHARS    256

typedef struct trie_node {
  struct trie_node *next[MAX_CHARS];
  void *value_ptr;
  uint64_t prefix;
  bool is_leaf;
} trie_node_t;

typedef struct strk_map_node {
  trie_node_t *root;
} strk_map_node_t;


strk_map_node_t *strk_map_create(); 
int strk_map_insert(strk_map_node_t *mp, const char *key, void *value_ptr);
void *strk_map_find(strk_map_node_t *root, const char *key);
int strk_map_delete(strk_map_node_t *root, const char *key);

#endif