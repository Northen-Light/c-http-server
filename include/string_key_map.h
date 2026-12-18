#ifndef STRING_MAP_H
#define STRING_MAP_H

#include <stdbool.h>
#include <stdint.h>

#define MAX_CHARS    256

typedef struct trie_node {
  struct trie_node *next[MAX_CHARS];
  void *value_ptr;
  uint64_t prefix;
  bool is_leaf;
} trie_node_t;

typedef struct string_key_map_node {
  trie_node_t *root;
} string_key_map_node_t;


string_key_map_node_t *string_key_map_create(); 
int string_key_map_insert(string_key_map_node_t *mp, const char *key, void *value_ptr);
void *string_key_map_find(string_key_map_node_t *root, const char *key);
int string_key_map_delete(string_key_map_node_t *root, const char *key);

#endif