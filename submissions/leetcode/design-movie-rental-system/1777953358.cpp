class MovieRentingSystem {
    struct Node {
        int shop, movie, price;
        bool operator<(const Node& other) const {
            if (price != other.price) return price < other.price;
            if (shop != other.shop) return shop < other.shop;
            return movie < other.movie;
        }
    };

    unordered_map<int, set<Node>> availableByMovie;

    set<Node> rentedSet;

    unordered_map<long long, Node> byPair;

    long long key(int shop, int movie) {
        return (static_cast<long long>(shop) << 32) ^ (movie & 0xffffffffLL);
    }

public:
    MovieRentingSystem(int n, vector<vector<int>>& entries) {
        for (auto& e : entries) {
            int shop = e[0], movie = e[1], price = e[2];
            Node node{shop, movie, price};
            byPair[key(shop, movie)] = node;
            availableByMovie[movie].insert(node);
        }
    }

    vector<int> search(int movie) {
        vector<int> ans;
        auto it = availableByMovie.find(movie);
        if (it == availableByMovie.end()) return ans;
        int count = 0;
        for (auto& node : it->second) {
            ans.push_back(node.shop);
            if (++count == 5) break;
        }
        return ans;
    }

    void rent(int shop, int movie) {
        long long k = key(shop, movie);
        Node node = byPair[k];
        availableByMovie[movie].erase(node);
        rentedSet.insert(node);
    }

    void drop(int shop, int movie) {
        long long k = key(shop, movie);
        Node node = byPair[k];
        rentedSet.erase(node);
        availableByMovie[movie].insert(node);
    }

    vector<vector<int>> report() {
        vector<vector<int>> ans;
        int count = 0;
        for (auto& node : rentedSet) {
            ans.push_back({node.shop, node.movie});
            if (++count == 5) break;
        }
        return ans;
    }
};
