// https://usaco.org/index.php?page=viewproblem2&cpid=839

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

using ull = uint64_t;

struct Bitset
{
    int n;
    vector<ull> a;

    Bitset(int n = 0) : n(n), a((n + 63) / 64) {}

    // 设置第 x 位
    void set(int x)
    {
        a[x >> 6] |= 1ULL << (x & 63);
    }

    // 清除第 x 位
    void reset(int x)
    {
        a[x >> 6] &= ~(1ULL << (x & 63));
    }

    // 查询第 x 位
    bool test(int x) const
    {
        return (a[x >> 6] >> (x & 63)) & 1;
    }

    // 清空
    void clear()
    {
        fill(a.begin(), a.end(), 0);
    }

    // 左移 k 位
    Bitset operator<<(int k) const
    {
        Bitset res(n);
        if (k >= n)
            return res;

        int d = k >> 6;
        int s = k & 63;

        for (int i = (int)a.size() - 1; i >= d; i--)
        {
            res.a[i] |= a[i - d] << s;

            if (s && i - d - 1 >= 0)
                res.a[i] |= a[i - d - 1] >> (64 - s);
        }

        return res;
    }

    // 右移 k 位
    Bitset operator>>(int k) const
    {
        Bitset res(n);
        if (k >= n)
            return res;

        int d = k >> 6;
        int s = k & 63;

        for (int i = 0; i + d < (int)a.size(); i++)
        {
            res.a[i] |= a[i + d] >> s;

            if (s && i + d + 1 < (int)a.size())
                res.a[i] |= a[i + d + 1] << (64 - s);
        }

        return res;
    }

    // 查找 [l, r] 内第一个为 1 的位置
    // 不存在返回 -1
    int find_first(int l, int r) const
    {
        if (l > r || l < 0 || r >= n)
            return -1;

        int L = l >> 6;
        int R = r >> 6;

        for (int i = L; i <= R; i++)
        {
            ull mask = a[i];

            // 去掉 l 左边的位
            if (i == L)
                mask &= (~0ULL << (l & 63));

            // 去掉 r 右边的位
            if (i == R && (r & 63) != 63)
                mask &= ((1ULL << ((r & 63) + 1)) - 1);

            if (mask)
            {
                return i * 64 + __builtin_ctzll(mask);
            }
        }

        return -1;
    }

    // 查找 [l, r] 内第一个为 0 的位置
    int find_first_zero(int l, int r) const
    {
        if (l > r || l < 0 || r >= n)
            return -1;

        int L = l >> 6;
        int R = r >> 6;

        for (int i = L; i <= R; i++)
        {
            ull mask = ~a[i];

            if (i == L)
                mask &= (~0ULL << (l & 63));

            if (i == R && (r & 63) != 63)
                mask &= ((1ULL << ((r & 63) + 1)) - 1);

            if (mask)
                return i * 64 + __builtin_ctzll(mask);
        }

        return -1;
    }

    // 按位或
    Bitset operator|(const Bitset &b) const
    {
        Bitset res(n);
        for (int i = 0; i < (int)a.size(); i++)
            res.a[i] = a[i] | b.a[i];
        return res;
    }

    // 按位与
    Bitset operator&(const Bitset &b) const
    {
        Bitset res(n);
        for (int i = 0; i < (int)a.size(); i++)
            res.a[i] = a[i] & b.a[i];
        return res;
    }

    // 按位异或
    Bitset operator^(const Bitset &b) const
    {
        Bitset res(n);
        for (int i = 0; i < (int)a.size(); i++)
            res.a[i] = a[i] ^ b.a[i];
        return res;
    }
};

const int MAXN = 253;
const int MAXW = 1003;

vector<long long> dp(250003);
vector<Bitset> dp1(250003, Bitset(MAXW));

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("talent.in", "r", stdin);
    freopen("talent.out", "w", stdout);

    int N, W;
    cin >> N >> W;

    int sumT = 0;
    for (int i = 0; i < N; i++)
    {
        int w, t;
        cin >> w >> t;

        for (int j = sumT; j > 0; j--)
        {
            if (dp[j] && (0 == dp[j + t] || dp[j + t] > dp[j] + w))
            {
                dp[j + t] = dp[j] + w;
            }
            
            if (w >= W)
            {
                int idx = dp1[j].find_first(1, W);
                if (0 < idx)
                {
                    if (0 == dp[j + t] || dp[j + t] > idx + w)
                    {
                        dp[j + t] = idx + w;
                    }
                }
            }
            else
            {
                int idx = dp1[j].find_first(W - w, W);
                if (0 < idx)
                {
                    if (0 == dp[j + t] || dp[j + t] > idx + w)
                    {
                        dp[j + t] = idx + w;
                    }
                }

                dp1[j + t] = (dp1[j] << w) | dp1[j + t];
            }
        }

        if (w >= W)
        {
            if (0 == dp[t] || dp[t] > w)
            {
                dp[t] = w;
            }
        }
        else
        {
            dp1[t].set(w);
        }

        sumT += t;
    }
 
    double ans = 0;
    for (int i = 1; i <= sumT; i++)
    {
        if (0 < dp[i])
        {
            ans = max(ans, (double)i / (double)dp[i]);
        }
    }

    cout << trunc(ans * 1000.0) << "\n";

    return 0;
}
