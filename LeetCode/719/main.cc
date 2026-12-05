// https://leetcode.cn/problems/find-k-th-smallest-pair-distance/description/

#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <stdio.h>
#include <string.h>
#include <iostream>
#include <fstream>
#include <set>
#include <queue>
#include <stack>
#include <unordered_map>
#include <bitset>

using namespace std;

class Solution
{
public:
    int smallestDistancePair(vector<int> &nums, int k)
    {
        int ret = 0;
        const int MAXDIST = 1000003;

        bitset<MAXDIST> dp;
        sort(nums.begin(), nums.end());
        
        for (int i = 1; i < nums.size(); i++) {
            dp |= (dp << (nums[i] - nums[i - 1]));
            dp[nums[i] - nums[i - 1]] = 1;
        }

        vector<int> dist;
        for (int i = 0; i < MAXDIST; i++) {
            if (dp[i]) {
                dist.push_back(i);
            }
        }

        

        return ret;
    }
};

int main()
{
    int n, k;
    cin >> k >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    Solution s;
    cout << s.smallestDistancePair(nums, k) << endl;

    return 0;
}
