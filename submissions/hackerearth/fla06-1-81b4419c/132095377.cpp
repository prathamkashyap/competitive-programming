#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Coin {
    int val;

public:
    void setvalue(int x) {
        val = x;
    }

    int getvalue() const {
        return val;
    }
};

class Note {
    int val;

public:
    void setvalue(int x) {
        val = x;
    }

    int getvalue() const {
        return val;
    }
};

template <typename T>
class Bag {
    vector<T> items;

public:
    void add(const T& x) {
        items.push_back(x);
    }

    void display() const {
        for (const T& x : items)
            cout << x.getvalue() << '\n';
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    Bag<Coin> coins;
    Bag<Note> notes;

    for (int i = 0; i < n; ++i) {
        string s;
        int val;

        cin >> s >> val;

        if (s == "Coin") {
            Coin c;
            c.setvalue(val);
            coins.add(c);
        } else {
            Note x;
            x.setvalue(val);
            notes.add(x);
        }
    }

    cout << "Coins :\n";
    coins.display();

    cout << "Notes :\n";
    notes.display();

    return 0;
}