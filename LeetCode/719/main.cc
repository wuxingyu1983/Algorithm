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
        bitset<MAXDIST> st;
        sort(nums.begin(), nums.end());

        for (int i = 1; i < nums.size(); i++)
        {
            dp <<= nums[i] - nums[i - 1];
            dp[nums[i] - nums[i - 1]] = 1;

            st |= dp;
        }

        vector<int> dist;
        for (int i = 0; i < MAXDIST; i++)
        {
            if (st[i])
            {
                dist.push_back(i);
            }
        }

        int lo = 0, hi = dist.size() - 1;
        while (lo < hi)
        {
            int mid = lo + (hi - lo) / 2;
            int count = 0; // 距离小于 dist[mid] 的个数
            for (int i = 0; i < nums.size(); i++)
            {
                count += lower_bound(nums.begin() + i, nums.end(), nums[i] + dist[mid]) - (nums.begin() + i) - 1;
            }

            if (count == k - 1)
            {
                lo = mid;
                break;
            }
            else
            {
                if (count >= k)
                {
                    hi = mid;
                }
                else
                {
                    // count < k - 1
                    int count2 = 0; // 距离小于等于 dist[mid] 的个数
                    for (int i = 0; i < nums.size(); i++)
                    {
                        count2 += upper_bound(nums.begin() + i, nums.end(), nums[i] + dist[mid]) - (nums.begin() + i) - 1;
                    }

                    if (count2 >= k)
                    {
                        lo = mid;
                        break;
                    }
                    else
                    {
                        lo = mid + 1;
                    }
                }
            }
        }

        ret = dist[lo];

        return ret;
    }
};

int main()
{
    int n, k;
    cin >> n >> k;

    vector<int> nums(n);
    for (int i = 0; i < n; i++)
    {
        cin >> nums[i];
    }

    Solution s;
    cout << s.smallestDistancePair(nums, k) << endl;

    return 0;
}
