class Solution {
public:
    string reverseVowels(string s) {
        unordered_set<char> vowels = {'a','e','i','o','u','A','E','I','O','U'};
        int left = 0, right = s.size() - 1;

        while (left < right) {
            while (left < right && vowels.find(s[left]) == vowels.end()) left++;
            while (left < right && vowels.find(s[right]) == vowels.end()) right--;
            if (left < right) {
                swap(s[left], s[right]);
                left++;
                right--;
            }
        }

        return s;
    }
};

/*
-------------------------------------------------------
Problem 345. Reverse Vowels of a String

Approach : Two Pointers
Pattern  : Two Pointer / In-place String Manipulation

Time      : O(n)
Aux Space : O(1)

Key Insight:
Use two pointers from both ends of the string.

- Move `left` until it points to a vowel.
- Move `right` until it points to a vowel.
- Swap the two vowels.
- Move both pointers inward.

Since every character is visited at most once, the
overall traversal is linear.

-------------------------------------------------------
*/

// class Solution {
// public:
//     bool isVowel(char c) {
//         return c == 'a' || c == 'e' || c == 'i' ||
//                c == 'o' || c == 'u' ||
//                c == 'A' || c == 'E' || c == 'I' ||
//                c == 'O' || c == 'U';
//     }

//     string reverseVowels(string s) {
//         int left = 0;
//         int right = s.size() - 1;

//         while (left < right) {
//             while (left < right && !isVowel(s[left]))
//                 left++;

//             while (left < right && !isVowel(s[right]))
//                 right--;

//             if (left < right) {
//                 swap(s[left], s[right]);
//                 left++;
//                 right--;
//             }
//         }

//         return s;
//     }
// };