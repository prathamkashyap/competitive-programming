from collections import defaultdict
class Solution:
    def queryResults(self, limit: int, queries: List[List[int]]) -> List[int]:
        ballToColor = {}
        colorCount = defaultdict(int)
        result = []

        for ball, color in queries:
            if ball in ballToColor:
                prev_color = ballToColor[ball]
                colorCount[prev_color] -= 1
                if colorCount[prev_color] == 0:
                    del colorCount[prev_color]
            
            ballToColor[ball] = color
            colorCount[color] += 1
            result.append(len(colorCount))

        return result