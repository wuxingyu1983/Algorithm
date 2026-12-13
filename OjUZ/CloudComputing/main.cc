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

class DynamicMaxSegTree2D {
private:
    static constexpr long long NEG_INF = numeric_limits<long long>::lowest();

    // 内层线段树节点（维护 y 轴）
    struct NodeY {
        int ls = 0, rs = 0;
        long long val = NEG_INF;
    };

    // 外层线段树节点（维护 x 轴）
    struct NodeX {
        int ls = 0, rs = 0;
        int root_y = 0; // 指向该外层节点对应的内层线段树根节点
    };

    long long min_x, max_x, min_y, max_y;
    int root_x = 0;
    vector<NodeX> tx;
    vector<NodeY> ty;

    int new_node_x() {
        tx.push_back(NodeX{});
        return static_cast<int>(tx.size()) - 1;
    }

    int new_node_y() {
        ty.push_back(NodeY{});
        return static_cast<int>(ty.size()) - 1;
    }

    // 获取某个内层节点的值，空节点返回负无穷
    long long get_val_y(int vy) const {
        return vy ? ty[vy].val : NEG_INF;
    }

    // 在内层线段树中查询单点 y 的值（用于合并外层非叶子节点）
    long long point_query_y(int vy, long long ly, long long ry, long long y) const {
        if (!vy) return NEG_INF;
        if (ly == ry) return ty[vy].val;
        long long mid = ly + (ry - ly) / 2;
        if (y <= mid) return point_query_y(ty[vy].ls, ly, mid, y);
        return point_query_y(ty[vy].rs, mid + 1, ry, y);
    }

    // 内层动态开点更新
    void update_y(int& vy, long long ly, long long ry, long long y, long long val, int ls_x, int rs_x, bool is_leaf_x) {
        if (!vy) vy = new_node_y();
        if (ly == ry) {
            if (is_leaf_x) {
                // 外层是叶子：直接覆盖赋值（若需取历史最大值可改为 max(ty[vy].val, val)）
                ty[vy].val = val;
            } else {
                // 外层非叶子：查询左右外层儿子对应内层树中同一 y 位置的值并取 max
                long long v1 = ls_x ? point_query_y(tx[ls_x].root_y, min_y, max_y, y) : NEG_INF;
                long long v2 = rs_x ? point_query_y(tx[rs_x].root_y, min_y, max_y, y) : NEG_INF;
                ty[vy].val = max(v1, v2);
            }
            return;
        }
        long long mid = ly + (ry - ly) / 2;
        if (y <= mid) {
            update_y(ty[vy].ls, ly, mid, y, val, ls_x, rs_x, is_leaf_x);
        } else {
            update_y(ty[vy].rs, mid + 1, ry, y, val, ls_x, rs_x, is_leaf_x);
        }
        ty[vy].val = max(get_val_y(ty[vy].ls), get_val_y(ty[vy].rs));
    }

    // 外层动态开点更新
    void update_x(int& vx, long long lx, long long rx, long long x, long long y, long long val) {
        if (!vx) vx = new_node_x();
        if (lx != rx) {
            long long mid = lx + (rx - lx) / 2;
            if (x <= mid) {
                update_x(tx[vx].ls, lx, mid, x, y, val);
            } else {
                update_x(tx[vx].rs, mid + 1, rx, x, y, val);
            }
        }
        update_y(tx[vx].root_y, min_y, max_y, y, val, tx[vx].ls, tx[vx].rs, lx == rx);
    }

    // 内层区间查询
    long long query_y(int vy, long long ly, long long ry, long long qy1, long long qy2) const {
        if (!vy || qy1 > ry || qy2 < ly) return NEG_INF;
        if (qy1 <= ly && ry <= qy2) return ty[vy].val;
        long long mid = ly + (ry - ly) / 2;
        return max(
            query_y(ty[vy].ls, ly, mid, qy1, qy2),
            query_y(ty[vy].rs, mid + 1, ry, qy1, qy2)
        );
    }

    // 外层区间查询
    long long query_x(int vx, long long lx, long long rx, long long qx1, long long qx2, long long qy1, long long qy2) const {
        if (!vx || qx1 > rx || qx2 < lx) return NEG_INF;
        if (qx1 <= lx && rx <= qx2) {
            return query_y(tx[vx].root_y, min_y, max_y, qy1, qy2);
        }
        long long mid = lx + (rx - lx) / 2;
        return max(
            query_x(tx[vx].ls, lx, mid, qx1, qx2, qy1, qy2),
            query_x(tx[vx].rs, mid + 1, rx, qx1, qx2, qy1, qy2)
        );
    }

public:
    // 支持任意坐标值域 [x_low, x_high] x [y_low, y_high]
    DynamicMaxSegTree2D(long long x_low, long long x_high, long long y_low, long long y_high)
        : min_x(x_low), max_x(x_high), min_y(y_low), max_y(y_high) {
        // 下标 0 作为空节点哨兵
        tx.reserve(100000);
        ty.reserve(2000000);
        tx.push_back(NodeX{});
        ty.push_back(NodeY{});
    }

    // 单点修改：将 (x, y) 的值更新为 val
    void update(long long x, long long y, long long val) {
        update_x(root_x, min_x, max_x, x, y, val);
    }

    // 矩形查询：查询 [x1, x2] x [y1, y2] 内的最大值，无点时返回 NEG_INF
    long long query(long long x1, long long y1, long long x2, long long y2) const {
        if (x1 > x2 || y1 > y2) return NEG_INF;
        return query_x(root_x, min_x, max_x, x1, x2, y1, y2);
    }
};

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

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> feqs;

    int n;
    cin >> n;

    int sumCost = 0;
    vector<Computer> computers(n);
    for (int i = 0; i < n; i++)
    {
        cin >> computers[i].c >> computers[i].f >> computers[i].v;
        feqs.push_back(computers[i].f);

        sumCost += computers[i].c;
    }

    int m;
    cin >> m;

    int sumBudget = 0;
    vector<Order> orders(m);
    for (int i = 0; i < m; i++)
    {
        cin >> orders[i].c >> orders[i].f >> orders[i].v;
        feqs.push_back(orders[i].v);

        sumBudget += orders[i].c;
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

    // 以 f, c 构造二维坐标系，f 最大值是 2000+2000=4000， c 最大值是 50x2000=100000
    const long long MAXF = 4001LL;
    const long long MAXC = 100000LL;
    DynamicMaxSegTree2D st(0, MAXF, 0, MAXC);

    vector<long long> cost(sumCost + 1);    // cost[c] 相当于 cost[f][c]
    cost[computers[n - 1].c] = computers[n - 1].v;
    st.update(computers[n - 1].f, computers[n - 1].c, 0LL - computers[n - 1].v);

    for (int i = n - 2; i >= 0; i--)
    {
        for (int j = sumCost; j > 0; j--)
        {
            if (cost[j])
            {
                // cost[j + computers[i].c]
                if (0 == cost[j + computers[i].c] || cost[j + computers[i].c] > cost[j] + computers[i].v)
                {
                    cost[j + computers[i].c] = cost[j] + computers[i].v;
                    st.update(computers[i].f, computers[i].c + j, 0LL - cost[j + computers[i].c]);
                }
            }
        }

        if (0 == cost[computers[i].c] || cost[computers[i].c] > computers[i].v)
        {
            cost[computers[i].c] = computers[i].v;
            st.update(computers[i].f, computers[i].c, 0LL - computers[i].v);
        }
    }

    long long ans = 0;
    vector<long long> budget(sumBudget + 1);
    budget[orders[0].c] = orders[0].v;
    long long minCost = st.query(orders[0].f, orders[0].c, MAXF, MAXC);
    ans = max(ans, orders[0].v) + minCost;

    for (int i = 1; i < m; i++)
    {
        for (int j = sumBudget; j > 0; j--)
        {
            if (budget[j])
            {
                if (0 == budget[j + orders[i].c] || budget[j + orders[i].c] < budget[j] + orders[i].v)
                {
                    budget[j + orders[i].c] = budget[j] + orders[i].v;

                    long long minCost = st.query(orders[i].f, j + orders[i].c, MAXF, MAXC);
                    ans = max(ans, budget[j + orders[i].c]) + minCost;
                }
            }
        }

        if (0 == budget[orders[i].c] || budget[orders[i].c] < orders[i].v)
        {
            budget[orders[i].c] = orders[i].v;

            long long minCost = st.query(orders[i].f, orders[i].c, MAXF, MAXC);
            ans = max(ans, orders[i].v) + minCost;
        }
    }

    cout << ans << "\n";

    return 0;
}
