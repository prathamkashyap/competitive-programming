/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
    unordered_map<Node*, Node*> cloned;

public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;

        if (cloned.find(node) != cloned.end()) {
            return cloned[node];
        }

        Node* cloneNode = new Node(node->val);
        cloned[node] = cloneNode;

        for (Node* neighbor : node->neighbors) {
            cloneNode->neighbors.push_back(cloneGraph(neighbor));
        }
        return cloneNode;
    }
};

/*
-------------------------------------------------------
Problem 133. Clone Graph

Approach : DFS + Hash Map
Pattern  : Graph Traversal, DFS

Time      : O(V + E)
Aux Space : O(V)
Output    : O(V + E)

Key Insight:
Use a hash map to maintain the mapping between every
original node and its cloned node. Create and store the
clone before recursively processing its neighbors.
This ensures that cycles are handled correctly and that
each original node is cloned exactly once.

-------------------------------------------------------
*/