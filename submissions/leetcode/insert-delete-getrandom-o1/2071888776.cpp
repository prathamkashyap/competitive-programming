/*

## Complexity Analysis

**Time Complexity:**
- `insert()` : `O(1)` average
- `remove()` : `O(1)` average
- `getRandom()` : `O(1)`

**Space Complexity:** `O(n)`
- The vector stores all elements.
- The hash map stores the index of every element.

*/

class RandomizedSet {
    vector<int> nums;
    unordered_map<int, int> indexMap;

public:
    RandomizedSet() {
        
    }
    
    bool insert(int val) {
        if (indexMap.count(val))
            return false;

        nums.push_back(val);
        indexMap[val] = nums.size() - 1;
        return true;
    }
    
    bool remove(int val) {
        if (!indexMap.count(val))
            return false;
        
        int idx = indexMap[val];
        int last = nums.back();

        nums[idx] = last;
        indexMap[last] = idx;

        nums.pop_back();
        indexMap.erase(val);

        return true;
    }
    
    int getRandom() {
        return nums[rand() % nums.size()];
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */