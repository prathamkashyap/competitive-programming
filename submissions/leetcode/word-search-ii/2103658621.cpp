class Solution {
public:
    struct Node {
        Node* child[26];
        string word;

        Node() {
            word = "";

            for (int i=0; i<26; i++) { 
                child[i] = nullptr;
            }
        }
    };

    Node* root;;
    vector<string> ans;

    void insert(string word) {
        Node* curr = root;

        for (char c : word) {
            int index = c - 'a';

            if (!curr -> child[index]) {
                curr->child[index] = new Node();
            }

            curr = curr->child[index];
        }
        curr->word = word;
    }

    void dfs(vector<vector<char>>& board, int i, int j, Node* node) {
        int m = board.size();
        int n = board[0].size();

        if (i < 0 || i >= m || j < 0 || j >= n)
            return;

        char c = board[i][j];

        if (c == '#')
            return;

        Node* next = node->child[c - 'a'];

        if (!next)
            return;

        if (!next->word.empty()) {
            ans.push_back(next->word);
            next->word = "";
        }

        board[i][j] = '#';

        dfs(board, i + 1, j, next);
        dfs(board, i - 1, j, next);
        dfs(board, i, j + 1, next);
        dfs(board, i, j - 1, next);

        board[i][j] = c;
    }

    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        root = new Node();

        for (string& word : words)
            insert(word);
        
        for (int i=0; i<board.size(); i++) {
            for (int j=0; j<board[0].size(); j++) {
                dfs(board, i, j, root);
            }
        }
        return ans;
    }
};

/*
-------------------------------------------------------
Problem 212. Word Search II

Approach : Trie + DFS + Backtracking
Pattern  : Trie, Matrix, DFS, Backtracking

Time      : O(W × L + M × N × 4^L)
Aux Space : O(W × L + L)

Key Insight:
Store all words in a Trie. During DFS, follow the Trie
along the current board path. If a character does not
exist as a Trie child, stop immediately because no word
can be formed from that prefix. When a Trie node contains
a complete word, add it to the answer.

-------------------------------------------------------
*/