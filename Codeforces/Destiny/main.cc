// https://codeforces.com/problemset/problem/840/D

#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <numeric>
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
#include <random>

using namespace std;

unordered_map<int, vector<int>> mp;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        mp[a[i]].push_back(i);
    }
    
    // 1. 种子：用 seed_seq 混合多个 random_device 输出，缓解单次播种熵不足
    random_device rd;
    seed_seq seed{rd(), rd(), rd(), rd()};
    mt19937 rng(seed);
    uniform_int_distribution<> dice;

    for (int i = 0; i < q; i++)
    {
        int l, r, k;
        cin >> l >> r >> k;

        int ans = -1;

        for (int j = 0; j < 50; j++)
        {
            int idx = dice(rng, uniform_int_distribution<int>::param_type{l, r});

            if (0 <= ans && ans <= a[idx])
            {
                continue;
            }

            int left = lower_bound(mp[a[idx]].begin(), mp[a[idx]].end(), l) - mp[a[idx]].begin();
            int right = upper_bound(mp[a[idx]].begin(), mp[a[idx]].end(), r) - mp[a[idx]].begin();
            int cnt = right - left;

            if (cnt * k > (r - l + 1))
            {
                if (0 > ans || ans > a[idx])
                {
                    ans = a[idx];
                }
            }
        }

        cout << ans << "\n";
    }

    return 0;
}
