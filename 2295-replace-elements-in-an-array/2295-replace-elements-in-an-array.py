class Solution:
    def arrayChange(self, nums: list[int], operations: list[list[int]]) -> list[int]:
        n = len(nums)
        mp = defaultdict(list)
        for i in range(0, n):
            mp[nums[i]].append(i)

        m = len(operations)
        for i in range(0, m):
            a = operations[i][0]
            b = operations[i][1]

            mp[b] = mp[a]
            mp.pop(a)
        
        for val , arr in mp.items():
            for idx in arr:
                nums[idx] = val
        
        return nums

