class Solution {
public:
    struct TrieNode {
        unordered_map<string, TrieNode*> children;
        bool deleted = false;
    };
    
    vector<vector<string>> deleteDuplicateFolder(vector<vector<string>>& paths) {
        TrieNode* root = new TrieNode();
        
        for (auto& path : paths) {
            TrieNode* node = root;
            for (string& folder : path) {
                if (node->children.find(folder) == node->children.end()) {
                    node->children[folder] = new TrieNode();
                }
                node = node->children[folder];
            }
        }
        
        unordered_map<string, TrieNode*> seen;
        serialize(root, seen);
        
        vector<vector<string>> result;
        dfs(root, {}, result);
        return result;
    }
    
private:
    string serialize(TrieNode* node, unordered_map<string, TrieNode*>& seen) {
        if (node->children.empty()) {
            return "";
        }
        
        vector<string> subtrees;
        for (auto& p : node->children) {
            string name = p.first;
            TrieNode* child = p.second;
            string subtree = serialize(child, seen);
            subtrees.push_back("(" + name + subtree + ")");
        }
        
        sort(subtrees.begin(), subtrees.end());
        string serialized = "";
        for (string& s : subtrees) {
            serialized += s;
        }
        
        if (seen.find(serialized) != seen.end()) {
            node->deleted = true;
            seen[serialized]->deleted = true;
        } else {
            seen[serialized] = node;
        }
        
        return serialized;
    }
    
    void dfs(TrieNode* node, vector<string> path, vector<vector<string>>& result) {
        for (auto& p : node->children) {
            string name = p.first;
            TrieNode* child = p.second;
            if (!child->deleted) {
                vector<string> newPath = path;
                newPath.push_back(name);
                result.push_back(newPath);
                dfs(child, newPath, result);
            }
        }
    }
};