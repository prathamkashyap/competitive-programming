/*
-------------------------------------------------------
Problem 1096. Brace Expansion II

Approach : Recursive Descent Parsing
Pattern  : Recursion, Parsing, Set Operations

Time      : Output-dependent
Aux Space : O(W * L)
Output    : O(W * L)

Key Insight:
The expression has two main operations:

    ','          -> Union
    Concatenation -> Cartesian Product

Use recursive descent:
- parseExpression() handles unions.
- parseTerm() handles concatenation.
- parseFactor() handles letters or {...}.

A set is used to automatically remove duplicate words
and keep the final result sorted.

W = number of distinct generated words
L = maximum word length

-------------------------------------------------------
*/

class Solution {
public:
    string s;
    int pos = 0;

    set<string> unite(const set<string>& a, const set<string>& b) {
        set<string> result = a;

        for (const string& word : b)
            result.insert(word);

        return result;
    }

    set<string> multiply(const set<string>& a, const set<string>& b) {
        set<string> result;

        for (const string& x : a) {
            for (const string& y : b) {
                result.insert(x + y);
            }
        }

        return result;
    }

    set<string> parseFactor() {
        if (s[pos] >= 'a' && s[pos] <= 'z') {
            return {string(1, s[pos++])};
        }

        pos++; // Skip '{'

        set<string> result = parseExpression();

        pos++; // Skip '}'

        return result;
    }

    set<string> parseTerm() {
        set<string> result = {""};

        while (pos < s.size() &&
               s[pos] != '}' &&
               s[pos] != ',') {

            set<string> current = parseFactor();

            result = multiply(result, current);
        }

        return result;
    }

    set<string> parseExpression() {
        set<string> result = parseTerm();

        while (pos < s.size() && s[pos] == ',') {
            pos++;

            set<string> current = parseTerm();

            result = unite(result, current);
        }

        return result;
    }

public:
    vector<string> braceExpansionII(string expression) {
        s = expression;
        pos = 0;

        set<string> result = parseExpression();

        return vector<string>(result.begin(), result.end());
    }
};