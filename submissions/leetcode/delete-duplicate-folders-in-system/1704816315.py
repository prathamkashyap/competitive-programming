class Solution:
    def deleteDuplicateFolder(self, paths: List[List[str]]) -> List[List[str]]:
        class TrieNode:
            def __init__(self):
                self.children = {}
                self.deleted = False
        
        root = TrieNode()
        
        for path in paths:
            node = root
            for folder in path:
                if folder not in node.children:
                    node.children[folder] = TrieNode()
                node = node.children[folder]
        
        def serialize(node):
            if not node.children:
                return ""
            
            subtrees = []
            for name in sorted(node.children.keys()):
                child = node.children[name]
                subtree = serialize(child)
                subtrees.append(f"({name}{subtree})")
            
            serialized = "".join(subtrees)
            
            if serialized in seen:
                node.deleted = True
                seen[serialized].deleted = True
            else:
                seen[serialized] = node
            
            return serialized
        
        seen = {}
        serialize(root)
        
        result = []
        
        def dfs(node, path):
            for name, child in node.children.items():
                if not child.deleted:
                    new_path = path + [name]
                    result.append(new_path)
                    dfs(child, new_path)
        
        dfs(root, [])
        return result