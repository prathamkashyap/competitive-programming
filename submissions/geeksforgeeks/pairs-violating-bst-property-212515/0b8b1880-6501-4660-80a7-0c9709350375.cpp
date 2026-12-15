/* BST Node Structure
class Node {
public:
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};
*/

class Solution {
    void inorder(Node* root, vector<int>& values) {
        if (!root)
            return;

        inorder(root->left, values);
        values.push_back(root->data);
        inorder(root->right, values);
    }

    long long mergeCount(vector<int>& arr, vector<int>& temp,
                         int left, int right) {
        if (left >= right)
            return 0;

        int mid = left + (right - left) / 2;

        long long count = mergeCount(arr, temp, left, mid);
        count += mergeCount(arr, temp, mid + 1, right);

        int i = left, j = mid + 1, k = left;

        while (i <= mid && j <= right) {
            if (arr[i] <= arr[j]) {
                temp[k++] = arr[i++];
            } else {
                temp[k++] = arr[j++];
                count += mid - i + 1;
            }
        }

        while (i <= mid)
            temp[k++] = arr[i++];

        while (j <= right)
            temp[k++] = arr[j++];

        for (int p = left; p <= right; p++)
            arr[p] = temp[p];

        return count;
    }

public:
    int pairsViolatingBST(Node* root) {
        vector<int> values;
        inorder(root, values);

        vector<int> temp(values.size());

        return (int)mergeCount(
            values, temp, 0, (int)values.size() - 1
        );
    }
};