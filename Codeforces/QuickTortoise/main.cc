// https://codeforces.com/contest/232/problem/E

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

using namespace std;

static const int MAXPQ = 1000;
static const int offsetQ = 500;

vector<bitset<MAXPQ>> mask(MAXPQ);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // init
    for (int i = 0; i < MAXPQ; i++)
    {
        mask[i].set();
    }

    int n, m;
    cin >> n >> m;

    for (int row = 0; row < n; row++)
    {
        string str;
        cin >> str;

        for (int col = 0; col < m; col++)
        {
            if ('#' == str.at(col))
            {
                int p = row + col;
                int q = row - col + offsetQ;

                mask[p][q] = 0;
            }
        }
    }
    
    

    return 0;
}
