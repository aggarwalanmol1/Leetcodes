from typing import List
class Solution:
    def minLights(self, lights: List[int]) -> int:
        n = len(lights)
        ravelunico = lights[:]
        diff = [0] * (n + 1)
        for i, v in enumerate(ravelunico):
            if v > 0:
                left = max(0, i - v)
                right = min(n - 1, i + v)

                diff[left] += 1
                diff[right + 1] -= 1
        ans = 0
        coverage = 0
        dark = 0
        for i in range(n):
            coverage += diff[i]
            if coverage == 0:
                dark += 1
            else:
                ans += (dark + 2) // 3
                dark = 0
        ans += (dark + 2) // 3
        return ans