class Solution {
public:
    bool canSeatAllPeople(int k, vector<int>& seats) {
        int n = seats.size();

        // Existing occupied seats must not be adjacent.
        for (int i = 1; i < n; i++) {
            if (seats[i] == 1 && seats[i - 1] == 1)
                return false;
        }

        if (k == 0)
            return true;

        // Greedily seat additional people.
        for (int i = 0; i < n; i++) {
            if (seats[i] == 0 &&
                (i == 0 || seats[i - 1] == 0) &&
                (i == n - 1 || seats[i + 1] == 0)) {

                seats[i] = 1;
                k--;

                if (k == 0)
                    return true;
            }
        }

        return false;
    }
};