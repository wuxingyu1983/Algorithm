// https://oj.uz/problem/view/CEOI18_clo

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
#include <climits>

using namespace std;

class Item
{
public:
    int t;   // 0 - computer, 1 - order
    int c, f;
    long long v;

    Item(int _t, int _c, int _f, long long _v) : t(_t), c(_c), f(_f), v(_v) {}
    Item() : t(0), c(0), f(0), v(0) {}
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Item> items;

    int n;
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        int c, f;
        long long v;
        cin >> c >> f >> v;

        items.push_back(Item(0, c, f, v));
    }

    int m;
    cin >> m;

    for (int i = 0; i < m; i++)
    {
        int c, f;
        long long v;
        cin >> c >> f >> v;

        items.push_back(Item(1, c, f, v));
    }

    sort(items.begin(), items.end(), [](const Item &a, const Item &b)
         { if (a.f > b.f)
            return true;
            else if (a.f == b.f && 0 == a.t)
            return true;
            else
            return false; });
    
    const long long MAXC = 100000LL;
    vector<long long> dp(MAXC + 1, LLONG_MIN);
    dp[0] = 0;

    for (int i = 0; i < items.size(); i++)
    {
        if (0 == items[i].t)
        {
            // computer
            for (int j = MAXC; j >= 0; j--)
            {
                if (LLONG_MIN != dp[j])
                {
                    if (LLONG_MIN == dp[j + items[i].c] || dp[j + items[i].c] < dp[j] - items[i].v)
                    {
                        dp[j + items[i].c] = dp[j] - items[i].v;
                    }
                }
            }
        }
        else
        {
            // order
            for (int j = items[i].c; j <= MAXC; j++)
            {
                if (LLONG_MIN != dp[j])
                {
                    if (LLONG_MIN == dp[j - items[i].c] || dp[j - items[i].c] < dp[j] + items[i].v)
                    {
                        dp[j - items[i].c] = dp[j] + items[i].v;
                    }
                }
            }
        }
    }

    long long ans = 0;

    for (int i = 0; i <= MAXC; i++)
    {
        ans = max(ans, dp[i]);
    }

    cout << ans << "\n";

    return 0;
}
