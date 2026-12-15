class NumberContainers {
private:
    unordered_map<int, int> indexToNum;
    unordered_map<int, set<int>> numToIndices;
    
public:
    NumberContainers() {
        
    }
    
    void change(int index, int number) {
        if (indexToNum.count(index)) {
            int oldNum = indexToNum[index];
            numToIndices[oldNum].erase(index);
            if (numToIndices[oldNum].empty()) {
                numToIndices.erase(oldNum);
            }
        }
        
        indexToNum[index] = number;
        numToIndices[number].insert(index);
    }
    
    int find(int number) {
        if (numToIndices.count(number) && !numToIndices[number].empty()) {
            return *numToIndices[number].begin();
        }
        return -1;
    }
};