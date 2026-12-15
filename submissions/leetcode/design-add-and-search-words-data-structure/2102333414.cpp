class WordDictionary {
public:
    struct Node {
        Node* child[26];
        bool isEnd;

        Node() {
            isEnd = false;

            for (int i=0; i<26; i++) {
                child[i] = nullptr;
            }
        }
    };

    Node* root;

    WordDictionary() {
        root = new Node();
    }
    
    void addWord(string word) {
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
        return dfs(word, 0, root);
    }

private:
    bool dfs(string& word, int index, Node* curr) {
        if (index == word.size())
            return curr->isEnd;

        char c = word[index];

        if (c != '.') {
            int next = c - 'a';

            if (!curr->child[next])
                return false;

            return dfs(word, index+1, curr->child[next]);
        }

        for (int i=0; i<26; i++) {
            if (curr -> child[i] && dfs(word, index+1, curr->child[i])) {
                return true;
            }
        }

        return false;
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */

 /*

-------------------------------------------------------
Problem 211. Design Add and Search Words Data Structure

Approach : Trie + DFS Backtracking
Pattern  : Trie, String, DFS, Backtracking

Time:
    addWord → O(L)
    search  → O(26^L) worst case

Aux Space : O(N × L)

Key Insight:
Store all words in a Trie. For a normal character,
follow its corresponding child. When '.' is encountered,
the character can be anything, so recursively try all
existing children. Return true as soon as one path forms
a complete word.

-------------------------------------------------------

 */