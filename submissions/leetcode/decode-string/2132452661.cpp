class Solution {
public:
    string decodeString(string s) {
        stack<int> counts;
        stack<string> strings;

        string current;
        int number = 0;

        for (char c : s) {
            if (isdigit(c)) {
                number = number * 10 + (c - '0');
            } else if (c == '[') {
                counts.push(number);
                strings.push(current);

                number = 0;
                current.clear();
            } else if (c == ']') {
                int repeat = counts.top();
                counts.pop();

                string previous = strings.top();
                strings.pop();

                while (repeat--)
                    previous += current;

                current = previous;
            } else {
                current += c;
            }
        }

        return current;
    }
};

/*
-------------------------------------------------------
Problem 394. Decode String

Approach : Stack Simulation
Pattern  : String / Stack

Time      : O(L)
Aux Space : O(L)
Output    : O(L)

Key Insight:
When '[' is encountered, save the current string and
repeat count, then start building a new substring.

When ']' is encountered, repeat the current substring
and append it to the string saved before '['.

The stacks preserve the order of nested expressions.

-------------------------------------------------------
*/