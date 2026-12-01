#include <stdbool.h>
#include <stdlib.h>

typedef struct TrieNode {
    struct TrieNode* children[26];
    bool isEndOfWord;
} TrieNode;

typedef struct {
    TrieNode* root;
} WordDictionary;

// Helper function to allocate and initialize a new TrieNode
TrieNode* createNode() {
    TrieNode* node = (TrieNode*)malloc(sizeof(TrieNode));
    node->isEndOfWord = false;
    for (int i = 0; i < 26; i++) {
        node->children[i] = NULL;
    }
    return node;
}

WordDictionary* wordDictionaryCreate() {
    WordDictionary* obj = (WordDictionary*)malloc(sizeof(WordDictionary));
    obj->root = createNode();
    return obj;
}

void wordDictionaryAddWord(WordDictionary* obj, char* word) {
    TrieNode* curr = obj->root;
    for (int i = 0; word[i] != '\0'; i++) {
        int idx = word[i] - 'a';
        if (curr->children[idx] == NULL) {
            curr->children[idx] = createNode();
        }
        curr = curr->children[idx];
    }
    curr->isEndOfWord = true;
}

// DFS helper to support '.' wildcard branching
bool searchHelper(TrieNode* node, char* word, int index) {
    if (node == NULL) return false;
    if (word[index] == '\0') return node->isEndOfWord;

    if (word[index] == '.') {
        for (int i = 0; i < 26; i++) {
            if (node->children[i] != NULL) {
                if (searchHelper(node->children[i], word, index + 1)) {
                    return true;
                }
            }
        }
        return false;
    } else {
        int idx = word[index] - 'a';
        return searchHelper(node->children[idx], word, index + 1);
    }
}

bool wordDictionarySearch(WordDictionary* obj, char* word) {
    return searchHelper(obj->root, word, 0);
}

// Helper to recursively free Trie nodes
void freeTrie(TrieNode* node) {
    if (node == NULL) return;
    for (int i = 0; i < 26; i++) {
        freeTrie(node->children[i]);
    }
    free(node);
}

void wordDictionaryFree(WordDictionary* obj) {
    if (obj == NULL) return;
    freeTrie(obj->root);
    free(obj);
}