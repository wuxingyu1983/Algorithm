// https://usaco.org/index.php?page=viewproblem2&cpid=897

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

const long long MOD = 1000000007;

class Word
{
public:
    int len, type;
    Word(int _l, int _t) : len(_l), type(_t) {}
    Word() : len(0), type(0) {}
};

long long mod_pow(long long base, int exp)
{
    long long res = 1;
    while (exp > 0)
    {
        if (exp & 1)
        {
            res = res * base % MOD;
        }
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("poetry.in", "r", stdin);
    freopen("poetry.out", "w", stdout);

    int n, m, k;
    cin >> n >> m >> k;

    vector<Word> words(n);
    for (int i = 0; i < n; i++)
    {
        cin >> words[i].len >> words[i].type;
    }

    sort(words.begin(), words.end(), [](const Word &a, const Word &b)
         { return a.len < b.len; });

    vector<long long> dp(k + 1);
    dp[0] = 1;

    for (int ik = 1; ik <= k; ik++)
    {
        for (int i = 0; i < n; i++)
        {
            if (0 > ik - words[i].len)
            {
                break;
            }

            if (dp[ik - words[i].len])
            {
                dp[ik] += dp[ik - words[i].len];
                dp[ik] %= MOD;
            }
        }
    }

    unordered_map<int, long long> typeSums;
    for (int i = 0; i < n; i++)
    {
        if (0 <= k - words[i].len && dp[k - words[i].len])
        {
            typeSums[words[i].type] += dp[k - words[i].len];
            typeSums[words[i].type] %= MOD;
        }
    }

    vector<int> lines(27, 0);
    for (int i = 0; i < m; i++)
    {
        char t;
        cin >> t;

        lines[t - 'A'] ++;
    }
    
    long long ans = 0;

    for (int i = 0; i < 26; i++)
    {
        if (lines[i])
        {
            long long tmp = 0;

            for (const auto &[key, val] : typeSums)
            {
                tmp += mod_pow(val, lines[i]);
                tmp %= MOD;
            }

            if (0 == ans)
            {
                ans = tmp;
            }
            else
            {
                ans *= tmp;
                ans %= MOD;
            }
        }
    }

    cout << ans << "\n";
    
    return 0;
}
