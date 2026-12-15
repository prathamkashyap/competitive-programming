class Solution {
public:
    int minimumBoxes(vector<int>& apple, vector<int>& capacity) {
        sort(apple.begin(), apple.end(), greater<int>());
        sort(capacity.begin(), capacity.end(), greater<int>());
        
        int total_apples = accumulate(apple.begin(), apple.end(), 0);
        int box_count = 0;
        int current_capacity = 0;

        for (int i = 0; i < capacity.size(); i++) {
            if (total_apples <= 0) break;
            current_capacity += capacity[i];
            box_count++;
            total_apples -= capacity[i];
        }

        return box_count;
    }
};
