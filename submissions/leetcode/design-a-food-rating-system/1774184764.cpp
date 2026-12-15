class FoodRatings {
public:
    struct Food {
        string name;
        int rating;
        Food(string n, int r) : name(n), rating(r) {}
    };

    struct Comparator {
        bool operator()(const Food* a, const Food* b) const {
            if (a->rating != b->rating) return a->rating > b->rating; // descending rating
            return a->name < b->name; // ascending lex order
        }
    };

    unordered_map<string, Food*> foodMap;
    unordered_map<string, string> foodToCuisine;
    unordered_map<string, set<Food*, Comparator>> cuisineMap;

    FoodRatings(vector<string>& foods, vector<string>& cuisines, vector<int>& ratings) {
        int n = foods.size();
        for (int i = 0; i < n; i++) {
            Food* f = new Food(foods[i], ratings[i]);
            foodMap[foods[i]] = f;
            foodToCuisine[foods[i]] = cuisines[i];
            cuisineMap[cuisines[i]].insert(f);
        }
    }

    void changeRating(string food, int newRating) {
        Food* f = foodMap[food];
        string cuisine = foodToCuisine[food];
        cuisineMap[cuisine].erase(f);
        f->rating = newRating;
        cuisineMap[cuisine].insert(f);
    }

    string highestRated(string cuisine) {
        return (*cuisineMap[cuisine].begin())->name;
    }

    ~FoodRatings() {
        for (auto& pair : foodMap) {
            delete pair.second;
        }
    }
};