class Solution {
public:
    struct TrieNode {
        int child[26];
        int count;

        TrieNode() {
            for (int i = 0; i < 26; i++)
                child[i] = -1;

            count = 0;
        }
    };

    vector<string> findPrefixes(vector<string>& arr) {
        vector<TrieNode> trie(1);

        // Build Trie and count how many words pass through each node.
        for (string &word : arr) {
            int node = 0;

            for (char ch : word) {
                int c = ch - 'a';

                if (trie[node].child[c] == -1) {
                    trie[node].child[c] = trie.size();
                    trie.push_back(TrieNode());
                }

                node = trie[node].child[c];
                trie[node].count++;
            }
        }

        vector<string> ans;

        // Find the first node whose count is 1.
        for (string &word : arr) {
            int node = 0;
            string prefix;

            for (char ch : word) {
                int c = ch - 'a';
                node = trie[node].child[c];

                prefix += ch;

                if (trie[node].count == 1)
                    break;
            }

            ans.push_back(prefix);
        }

        return ans;
    }
};