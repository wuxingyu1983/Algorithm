// https://cses.fi/problemset/task/1665/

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

const int MAXN = 100;
const int MAXX = 5000;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;

    vector<int> workers(n);
    for (int i = 0; i < n; i++)
    {
        cin >> workers[i];
    }
    sort(workers.begin(), workers.end());

    

    return 0;
}
