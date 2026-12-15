/*
-------------------------------------------------------
Problem 1268. Search Suggestions System

Approach : Sorting + Binary Search
Pattern  : String, Binary Search, Prefix Search

Time      : O(P log P + S log P * L)
Aux Space : O(1)
Output    : O(S * 3)

Key Insight:
Sort all products lexicographically.

For every prefix of searchWord, use lower_bound() to
find the first product that could match the prefix.
Then check at most three consecutive products.

Since matching products are contiguous after sorting,
the first three valid products are exactly the three
lexicographically smallest suggestions.

P = number of products
S = length of searchWord
L = maximum product length

-------------------------------------------------------
*/

class Solution {
public:
    vector<vector<string>> suggestedProducts(vector<string>& products,
                                               string searchWord) {
        sort(products.begin(), products.end());

        vector<vector<string>> ans;
        string prefix;

        for (char ch : searchWord) {
            prefix += ch;

            vector<string> current;

            int index = lower_bound(products.begin(),
                                    products.end(),
                                    prefix) - products.begin();

            for (int i = index;
                 i < products.size() && current.size() < 3;
                 i++) {

                if (products[i].compare(0, prefix.size(), prefix) == 0)
                    current.push_back(products[i]);
                else
                    break;
            }

            ans.push_back(current);
        }

        return ans;
    }
};