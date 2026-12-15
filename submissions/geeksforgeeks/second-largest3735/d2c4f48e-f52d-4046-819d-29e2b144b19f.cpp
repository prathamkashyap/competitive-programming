
// User function template for C++
class Solution {
  public:
    // Function returns the second
    // largest elements
    int getSecondLargest(vector<int> &arr) {
        int max = 0, sec = -1;
        for (int i=0; i<arr.size(); i++){
            if (arr[i] > max){
                if (arr[i] != max && max != 0) sec = max;
                max = arr[i];
            }
            if (arr[i] < max && arr[i] > sec) sec = arr[i];
        }
        return sec;
    }
};

