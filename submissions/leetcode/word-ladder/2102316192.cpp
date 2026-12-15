class Solution {
public:
    int ladderLength(string beginWord, string endWord,
                     vector<string>& wordList) {
        unordered_set<string> words(wordList.begin(), wordList.end());

        if (!words.count(endWord))
            return 0;

        queue<pair<string, int>> q;
        q.push({beginWord, 1});

        words.erase(beginWord);

        while (!q.empty()) {
            string word = q.front().first;
            int steps = q.front().second;
            q.pop();

            if (word == endWord)
                return steps;

            for (int i = 0; i < word.size(); i++) {
                char original = word[i];

                for (char c = 'a'; c <= 'z'; c++) {
                    if (c == original)
                        continue;

                    word[i] = c;

                    if (words.count(word)) {
                        words.erase(word);
                        q.push({word, steps + 1});
                    }
                }

                word[i] = original;
            }
        }

        return 0;
    }
};

/*

-------------------------------------------------------
Problem 127. Word Ladder

Approach : BFS + Hash Set
Pattern  : Graph, Shortest Path, BFS

Time      : O(N × L × 26)
Aux Space : O(N)

Key Insight:
Treat each word as a graph node. Generate neighboring
words by changing one character at a time. Since every
transformation has equal cost, BFS guarantees the
shortest transformation sequence. Words are removed
from the hash set once visited so that each word is
processed only once.

-------------------------------------------------------

*/