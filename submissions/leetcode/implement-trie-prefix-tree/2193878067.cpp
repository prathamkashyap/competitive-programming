// class Trie {
// public:
//     struct Node {
//         Node* child[26];
//         bool isEnd;

//         Node() {
//             isEnd = false;

//             for (int i=0; i<26; i++) {
//                 child[i] = nullptr;
//             }
//         }
//     };

//     Node* root;

//     Trie() {
//         root = new Node();
//     }
    
//     void insert(string word) {
//         Node* curr = root;

//         for (char c : word) {
//             int index = c - 'a';

//             if (!curr->child[index])
//                 curr->child[index] = new Node();

//             curr = curr->child[index];
//         }

//         curr->isEnd = true;
//     }
    
//     bool search(string word) {
//         Node* curr = root;

//         for (char c : word) {
//             int index = c - 'a';

//             if (!curr->child[index])
//                 return false;

//             curr = curr->child[index];
//         }

//         return curr->isEnd;
//     }
    
//     bool startsWith(string prefix) {
//         Node* curr = root;

//         for (char c : prefix) {
//             int index = c - 'a';

//             if (!curr->child[index])
//                 return false;

//             curr = curr->child[index];
//         }

//         return true;
//     }
// };

// /**
//  * Your Trie object will be instantiated and called as such:
//  * Trie* obj = new Trie();
//  * obj->insert(word);
//  * bool param_2 = obj->search(word);
//  * bool param_3 = obj->startsWith(prefix);
//  */

//  /*

// -------------------------------------------------------
// Problem 208. Implement Trie (Prefix Tree)

// Approach : Trie
// Pattern  : String, Prefix Tree

// Time:
//     insert     → O(L)
//     search     → O(L)
//     startsWith → O(L)

// Aux Space : O(N × L)

// Key Insight:
// Each Trie node represents one character of a word.
// The path from the root to a node represents a prefix.
// isEnd marks whether that prefix is a complete inserted
// word.

// -------------------------------------------------------

//  */

/*
-------------------------------------------------------
Problem 208. Implement Trie (Prefix Tree)

Approach : Trie
Pattern  : String, Prefix Tree

Time:
    insert     -> O(L)
    search     -> O(L)
    startsWith -> O(L)

Aux Space : O(S)

Key Insight:
Each Trie node represents one character.

The path from the root to a node represents a prefix.
isEnd tells us whether that prefix forms a complete
inserted word.

For each character:
    index = c - 'a'

If the child does not exist, create a new node and
continue traversing.

-------------------------------------------------------
*/

class Trie {
public:
    struct Node {
        Node* child[26];
        bool isEnd;

        Node() {
            isEnd = false;

            for (int i = 0; i < 26; i++) {
                child[i] = nullptr;
            }
        }
    };

    Node* root;

    Trie() {
        root = new Node();
    }

    void insert(string word) {
        Node* curr = root;

        for (char c : word) {
            int index = c - 'a';

            if (!curr->child[index])
                curr->child[index] = new Node();

            curr = curr->child[index];
        }

        curr->isEnd = true;
    }

    bool search(string word) {
        Node* curr = root;

        for (char c : word) {
            int index = c - 'a';

            if (!curr->child[index])
                return false;

            curr = curr->child[index];
        }

        return curr->isEnd;
    }

    bool startsWith(string prefix) {
        Node* curr = root;

        for (char c : prefix) {
            int index = c - 'a';

            if (!curr->child[index])
                return false;

            curr = curr->child[index];
        }

        return true;
    }
};