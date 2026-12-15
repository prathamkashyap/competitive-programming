class Solution {
    class TrieNode {
        Map<String, TrieNode> children = new HashMap<>();
        boolean deleted = false;
    }
    
    public List<List<String>> deleteDuplicateFolder(List<List<String>> paths) {
        TrieNode root = new TrieNode();
        
        for (List<String> path : paths) {
            TrieNode node = root;
            for (String folder : path) {
                node.children.putIfAbsent(folder, new TrieNode());
                node = node.children.get(folder);
            }
        }
        
        Map<String, TrieNode> seen = new HashMap<>();
        serialize(root, seen);
        
        List<List<String>> result = new ArrayList<>();
        dfs(root, new ArrayList<>(), result);
        return result;
    }
    
    private String serialize(TrieNode node, Map<String, TrieNode> seen) {
        if (node.children.isEmpty()) {
            return "";
        }
        
        List<String> subtrees = new ArrayList<>();
        for (Map.Entry<String, TrieNode> entry : node.children.entrySet()) {
            String name = entry.getKey();
            TrieNode child = entry.getValue();
            String subtree = serialize(child, seen);
            subtrees.add("(" + name + subtree + ")");
        }
        
        Collections.sort(subtrees);
        String serialized = String.join("", subtrees);
        
        if (seen.containsKey(serialized)) {
            node.deleted = true;
            seen.get(serialized).deleted = true;
        } else {
            seen.put(serialized, node);
        }
        
        return serialized;
    }
    
    private void dfs(TrieNode node, List<String> path, List<List<String>> result) {
        for (Map.Entry<String, TrieNode> entry : node.children.entrySet()) {
            String name = entry.getKey();
            TrieNode child = entry.getValue();
            if (!child.deleted) {
                List<String> newPath = new ArrayList<>(path);
                newPath.add(name);
                result.add(newPath);
                dfs(child, newPath, result);
            }
        }
    }
}