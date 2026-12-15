class Solution {
public:
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        unordered_set<string> genes(bank.begin(), bank.end());

        if (!genes.count(endGene))
            return -1;

        queue<string> q;
        unordered_set<string> visited;

        q.push(startGene);
        visited.insert(startGene);

        string letters = "ACGT";
        int mutations = 0;

        while (!q.empty()) {
            int size = q.size();

            while (size--) {
                string current = q.front();
                q.pop();

                if (current == endGene)
                    return mutations;

                for (int i=0; i<current.size(); i++) {
                    char original = current[i];

                    for (char c : letters) {
                        if (c == original)
                            continue;

                        current[i] = c;

                        if (genes.count(current) && !visited.count(current)) {
                            visited.insert(current);
                            q.push(current);
                        }
                    }

                    current[i] = original;
                }
            }

            mutations++;
        }
        return -1;
    }
};

/*

-------------------------------------------------------
Problem 433. Minimum Genetic Mutation

Approach : BFS + Hash Set
Pattern  : Graph, Shortest Path, BFS

Time      : O(N × L × 4)
Aux Space : O(N)

Key Insight:
Treat every valid gene in the bank as a graph node.
From each gene, generate all genes that differ by one
character using A, C, G, and T. Since every mutation
costs exactly one step, BFS guarantees the minimum
number of mutations.

-------------------------------------------------------
*/