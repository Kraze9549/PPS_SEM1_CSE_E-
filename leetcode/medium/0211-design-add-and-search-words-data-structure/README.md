# Design Add and Search Words Data Structure

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

Design a data structure that supports adding new words and finding if a string matches any previously added string.

Implement the `WordDictionary` class:

- WordDictionary() Initializes the object.
- void addWord(word) Adds word to the data structure, it can be matched later.
- bool search(word) Returns true if there is any string in the data structure that matches word or false otherwise. word may contain dots '.' where dots can be matched with any letter.

 

 **Example:** 

```
Input
["WordDictionary","addWord","addWord","addWord","search","search","search","search"]
[[],["bad"],["dad"],["mad"],["pad"],["bad"],[".ad"],["b.."]]
Output
[null,null,null,null,false,true,true,true]

Explanation
WordDictionary wordDictionary = new WordDictionary();
wordDictionary.addWord("bad");
wordDictionary.addWord("dad");
wordDictionary.addWord("mad");
wordDictionary.search("pad"); // return False
wordDictionary.search("bad"); // return True
wordDictionary.search(".ad"); // return True
wordDictionary.search("b.."); // return True

```

 

 **Constraints:** 

- 1 <= word.length <= 25
- word in addWord consists of lowercase English letters.
- word in search consist of '.' or lowercase English letters.
- There will be at most 2 dots in word for search queries.
- At most 104 calls will be made to addWord and search.

## Solution

**Language:** C  
**Runtime:** 574 ms (beats 23.77%)  
**Memory:** 497.2 MB (beats 57.92%)  
**Submitted:** 2026-12-01T10:06:27.652Z  

```c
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
```

---

[View on LeetCode](https://leetcode.com/problems/design-add-and-search-words-data-structure/)