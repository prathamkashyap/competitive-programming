struct Packet {
    int source;
    int destination;
    int timestamp;
    bool operator<(Packet const &o) const {
        if (source != o.source) return source < o.source;
        if (destination != o.destination) return destination < o.destination;
        return timestamp < o.timestamp;
    }
};

class Router {
    int memoryLimit;
    queue<Packet> pktQueue;
    unordered_set<string> uniqueSet;
    unordered_map<int, vector<int>> destTimestamps;
    unordered_map<int,int> forwardedCount;  // number of forwarded packets per destination

    string encode(int s, int d, int t) {
        // encode uniquely s,d,t into a string or some stable representation
        return to_string(s) + "_" + to_string(d) + "_" + to_string(t);
    }

public:
    Router(int memoryLimit) : memoryLimit(memoryLimit) {}

    bool addPacket(int source, int destination, int timestamp) {
        Packet p{source, destination, timestamp};
        string key = encode(source, destination, timestamp);
        if (uniqueSet.count(key)) return false;
        if ((int)pktQueue.size() == memoryLimit) {
            forwardPacket();
        }
        pktQueue.push(p);
        uniqueSet.insert(key);
        destTimestamps[destination].push_back(timestamp);
        return true;
    }

    vector<int> forwardPacket() {
        if (pktQueue.empty()) return {};
        Packet p = pktQueue.front();
        pktQueue.pop();
        string key = encode(p.source, p.destination, p.timestamp);
        uniqueSet.erase(key);
        forwardedCount[p.destination]++;
        return {p.source, p.destination, p.timestamp};
    }

    int getCount(int destination, int startTime, int endTime) {
        auto &timestamps = destTimestamps[destination];
        if (timestamps.empty()) return 0;
        int skip = forwardedCount[destination];
        // we assume timestamps are in non-decreasing order due to problem constraint
        auto lb = lower_bound(timestamps.begin() + skip, timestamps.end(), startTime);
        auto ub = upper_bound(timestamps.begin() + skip, timestamps.end(), endTime);
        return ub - lb;
    }
};