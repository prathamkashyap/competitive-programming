class TaskManager {
public:
    // Custom comparator for the set to maintain priority order
    struct TaskComparator {
        bool operator()(const array<int, 3>& a, const array<int, 3>& b) const {
            // a = {userId, taskId, priority}, b = {userId, taskId, priority}
            if (a[2] != b[2]) return a[2] > b[2];  // Higher priority first
            return a[1] > b[1];  // Higher taskId first (tie breaker)
        }
    };
    
private:
    set<array<int, 3>, TaskComparator> taskSet;  // {userId, taskId, priority}
    unordered_map<int, array<int, 3>> taskMap;   // taskId -> {userId, taskId, priority}
    
public:
    TaskManager(vector<vector<int>>& tasks) {
        for (auto& task : tasks) {
            add(task[0], task[1], task[2]);
        }
    }
    
    void add(int userId, int taskId, int priority) {
        array<int, 3> newTask = {userId, taskId, priority};
        taskSet.insert(newTask);
        taskMap[taskId] = newTask;
    }
    
    void edit(int taskId, int newPriority) {
        if (taskMap.find(taskId) == taskMap.end()) return;
        
        // Remove old task from set
        taskSet.erase(taskMap[taskId]);
        
        // Update priority and re-insert
        taskMap[taskId][2] = newPriority;
        taskSet.insert(taskMap[taskId]);
    }
    
    void rmv(int taskId) {
        if (taskMap.find(taskId) == taskMap.end()) return;
        
        taskSet.erase(taskMap[taskId]);
        taskMap.erase(taskId);
    }
    
    int execTop() {
        if (taskSet.empty()) return -1;
        
        auto topTask = *taskSet.begin();
        int userId = topTask[0];
        int taskId = topTask[1];
        
        // Remove the executed task
        taskSet.erase(taskSet.begin());
        taskMap.erase(taskId);
        
        return userId;
    }
};

/**
 * Your TaskManager object will be instantiated and called as such:
 * TaskManager* obj = new TaskManager(tasks);
 * obj->add(userId,taskId,priority);
 * obj->edit(taskId,newPriority);
 * obj->rmv(taskId);
 * int param_4 = obj->execTop();
 */