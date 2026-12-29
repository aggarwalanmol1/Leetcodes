from typing import List
class Solution:
    def maxProfit(self, n: int, edges: List[List[int]], score: List[int]) -> int:
        pre = [0] * n
        for u, v in edges:
            pre[v] |= (1 << u)
        size = 1 << n
        full = size - 1
        dp = [-1] * size
        dp[0] = 0
        for mask in range(size):
            if dp[mask] == -1:
                continue
            pos = mask.bit_count() + 1
            remaining = full ^ mask
            while remaining:
                bit = remaining & -remaining
                remaining -= bit
                i = bit.bit_length() - 1
                if (mask & pre[i]) == pre[i]:
                    new_mask = mask | bit
                    profit = dp[mask] + score[i] * pos
                    if profit > dp[new_mask]:
                        dp[new_mask] = profit
        return dp[full]