// https://oj.uz/problem/view/NOI18_knapsack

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
#include <unordered_set>
#include <unordered_map>
#include <map>
#include <deque>
#include <bitset>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long s, n;
    cin >> s >> n;

    vector<vector<long long>> buckets(s + 1, vector<long long>());
    vector<long long> dp(s + 1, -1);
    dp[0] = 0;
    long long ans = 0;

    for (int i = 0; i < n; i++)
    {
        long long v, w, k;
        cin >> v >> w >> k;

        long long pre = 1;
        while (0 < k)
        {
            if (s >= w * min(pre, k))
            {
                buckets[w * min(pre, k)].push_back(v * min(pre, k));
            }

            k -= pre;
            pre <<= 1;
        }
    }

    for (int i = 1; i <= s; i++)
    {
        if (0 < buckets[i].size())
        {
            sort(buckets[i].begin(), buckets[i].end(), greater<long long>());

            for (int j = 0; j < min((int)(s / i), (int)buckets[i].size()); j++)
            {
                for (long long l = s - i; l >= 0; l--)
                {
                    if (dp[l] != -1)
                    {
                        dp[l + i] = max(dp[l + i], dp[l] + buckets[i][j]);
                        ans = max(ans, dp[l + i]);
                    }
                }
            }
        }
    }

    cout << ans << "\n";

    return 0;
}
