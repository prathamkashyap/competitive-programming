class Solution {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        vector<int> stk;

        for (int x : asteroids) {
            bool alive = true;

            while (alive && x < 0 && !stk.empty() && stk.back() > 0) {
                if (stk.back() < -x) {
                    stk.pop_back();
                } else if (stk.back() == -x) {
                    stk.pop_back();
                    alive = false;
                } else {
                    alive = false;
                }
            }

            if (alive) {
                stk.push_back(x);
            }
        }
        return stk;
    }
};

/*
-------------------------------------------------------
Problem 735. Asteroid Collision

Approach : Stack Simulation
Pattern  : Array / Stack

Time      : O(n)
Aux Space : O(n)
Output    : O(n)

Key Insight:
A collision occurs only between a positive asteroid
already in the stack and a negative incoming asteroid.

Keep removing smaller positive asteroids. If both have
equal sizes, remove both. If the stack is empty or its
top is negative, the incoming asteroid survives.

-------------------------------------------------------
*/