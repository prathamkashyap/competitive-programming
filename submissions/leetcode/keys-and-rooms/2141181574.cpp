/*
-------------------------------------------------------
Problem 841. Keys and Rooms

Approach : Depth-First Search
Pattern  : Graph, DFS, Reachability

Time      : O(n + k)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Treat each room as a graph node and every key as a
directed edge to another room.

Start DFS from room 0 and mark every reachable room.
If all rooms are visited, return true; otherwise false.

-------------------------------------------------------
*/

class Solution {
public:
    void dfs(int room, vector<vector<int>>& rooms, vector<bool>& visited) {
        visited[room] = true;

        for (int key : rooms[room]) {
            if (!visited[key])
                dfs(key, rooms, visited);
        }
    }

    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int n = rooms.size();

        vector<bool> visited(n, false);

        dfs(0, rooms, visited);

        for (bool room : visited) {
            if (!room)
                return false;
        }

        return true;
    }
};