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

using namespace std;

class Computer
{
public:
    int c, f;
    long long v;

    Computer(int _c, int _f, long long _v) : c(_c), f(_f), v(_v) {}
    Computer() : c(0), f(0), v(0) {}
};

class Order
{
public:
    int c, f;
    long long v;

    Order(int _c, int _f, long long _v) : c(_c), f(_f), v(_v) {}
    Order() : c(0), f(0), v(0) {}
};

int pos[100005];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> feqs;

    int n;
    cin >> n;

    int sum = 0;
    bitset<100005> mask;
    vector<Computer> computers(n);
    for (int i = 0; i < n; i++)
    {
        cin >> computers[i].c >> computers[i].f >> computers[i].v;
        feqs.push_back(computers[i].f);

        sum += computers[i].c;

        mask |= mask << computers[i].c;
        mask[computers[i].c] = 1;
    }

    vector<int> idxInDP;
    idxInDP.push_back(0);

    for (int i = 1; i <= sum; i++)
    {
        if (mask[i])
        {
            pos[i] = idxInDP.size();
            idxInDP.push_back(i);
        }
    }

    vector<vector<long long>> dp(n, vector<long long>(idxInDP.size() + 1));

    int m;
    cin >> m;

    vector<Order> orders(n);
    for (int i = 0; i < m; i++)
    {
        cin >> orders[i].c >> orders[i].f >> orders[i].v;
        feqs.push_back(orders[i].v);
    }

    // 排序、去重
    sort(feqs.begin(), feqs.end());
    feqs.erase(unique(feqs.begin(), feqs.end()), feqs.end());

    for (int i = 0; i < n; i++)
    {
        computers[i].f = lower_bound(feqs.begin(), feqs.end(), computers[i].f) - feqs.begin();
    }
 
    for (int i = 0; i < m; i++)
    {
        orders[i].f = lower_bound(feqs.begin(), feqs.end(), orders[i].f) - feqs.begin();
    }

    sort(computers.begin(), computers.end(), [](const Computer &a, const Computer &b)
         { return a.f < b.f; });
    sort(orders.begin(), orders.end(), [](const Order &a, const Order &b)
         { return a.f < b.f; });

    
        

    return 0;
}
