class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int l1 = nums1.size();
        int l2 = nums2.size();

        int merged[l1+l2];
        int i = 0, j = 0, k = 0;

        while (j < l1 && k < l2) {
            if (nums1[j] <= nums2[k]) {
                merged[i++] = nums1[j++];
            } else {
                merged[i++] = nums2[k++];
            }
        }

        while (j < l1) {
            merged[i++] = nums1[j++];
        }

        while (k < l2) {
            merged[i++] = nums2[k++];
        }

        int totalLength = l1 + l2;
        if (totalLength % 2 == 1) {
            return merged[totalLength / 2]; 
        } else {
            return (merged[totalLength / 2 - 1] + merged[totalLength / 2]) / 2.0;
        }
    }
};