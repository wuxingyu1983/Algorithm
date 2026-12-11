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

    vector<long long> values, weights;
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
                values.push_back(v * min(pre, k));
                weights.push_back(w * min(pre, k));
            }

            k -= pre;
            pre <<= 1;
        }
    }

    for (int i = 0; i < values.size(); i++)
    {
        for (long long j = s - weights[i]; j >= 0; j--)
        {
            if (dp[j] != -1)
            {
                dp[j + weights[i]] = max(dp[j + weights[i]], dp[j] + values[i]);
                ans = max(ans, dp[j + weights[i]]);
            }
        }
    }

    cout << ans << "\n";

    return 0;
}
