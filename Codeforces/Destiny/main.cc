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

vector<int> mp[300001];
int vis[300001];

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

    for (int i = 1; i <= q; i++)
    {
        int l, r, k;
        cin >> l >> r >> k;

        int ans = -1;

        for (int j = 0; j < 68; j++)
        {
            int idx = dice(rng, uniform_int_distribution<int>::param_type{l, r});
            int x = a[idx];

            if (i == vis[x])
            {
                continue;
            }

            vis[x] = i;

            if (-1 != ans && ans <= x)
            {
                continue;
            }

            const vector<int>& v = mp[x];
            int cnt = upper_bound(v.begin(), v.end(), r) - lower_bound(v.begin(), v.end(), l);

            if (cnt * k > (r - l + 1))
            {
                if (-1 == ans || ans > x)
                {
                    ans = x;
                }
            }
        }

        cout << ans << "\n";
    }

    return 0;
}
