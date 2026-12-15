class Solution {
public:
    double maxAverageRatio(vector<vector<int>>& classes, int extraStudents) {
        auto gain = [](int p, int t) -> double {
            return (p + 1) / static_cast<double>(t + 1) - p / static_cast<double>(t);
        };

        // Max-heap: (gain, pass, total)
        using T = tuple<double, int, int>;
        priority_queue<T> pq;

        for (auto& c : classes) {
            int p = c[0], t = c[1];
            pq.emplace(gain(p, t), p, t);
        }

        while (extraStudents--) {
            auto [g, p, t] = pq.top();
            pq.pop();
            ++p; ++t; // Add one brilliant student
            pq.emplace(gain(p, t), p, t);
        }

        double sum = 0.0;
        while (!pq.empty()) {
            auto [g, p, t] = pq.top();
            pq.pop();
            sum += p / static_cast<double>(t);
        }
        
        return sum / classes.size();
    }
};
