#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>

using namespace std;

template <typename T>
class DynamicMaxSegTree2D {
private:
    static constexpr T NEG_INF = numeric_limits<T>::lowest();

    // 内层线段树节点（维护 y 轴）
    struct NodeY {
        int ls = 0, rs = 0;
        T val = NEG_INF;
    };

    // 外层线段树节点（维护 x 轴）
    struct NodeX {
        int ls = 0, rs = 0;
        int root_y = 0; // 指向该外层节点对应的内层线段树根节点
    };

    T min_x, max_x, min_y, max_y;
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
    T get_val_y(int vy) const {
        return vy ? ty[vy].val : NEG_INF;
    }

    // 在内层线段树中查询单点 y 的值（用于合并外层非叶子节点）
    T point_query_y(int vy, long long ly, long long ry, long long y) const {
        if (!vy) return NEG_INF;
        if (ly == ry) return ty[vy].val;
        long long mid = ly + (ry - ly) / 2;
        if (y <= mid) return point_query_y(ty[vy].ls, ly, mid, y);
        return point_query_y(ty[vy].rs, mid + 1, ry, y);
    }

    // 内层动态开点更新
    void update_y(int& vy, long long ly, long long ry, long long y, T val, int ls_x, int rs_x, bool is_leaf_x) {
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
    void update_x(int& vx, long long lx, long long rx, long long x, long long y, T val) {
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
    T query_y(int vy, long long ly, long long ry, long long qy1, long long qy2) const {
        if (!vy || qy1 > ry || qy2 < ly) return NEG_INF;
        if (qy1 <= ly && ry <= qy2) return ty[vy].val;
        long long mid = ly + (ry - ly) / 2;
        return max(
            query_y(ty[vy].ls, ly, mid, qy1, qy2),
            query_y(ty[vy].rs, mid + 1, ry, qy1, qy2)
        );
    }

    // 外层区间查询
    T query_x(int vx, long long lx, long long rx, long long qx1, long long qx2, long long qy1, long long qy2) const {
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
    void update(long long x, long long y, T val) {
        update_x(root_x, min_x, max_x, x, y, val);
    }

    // 矩形查询：查询 [x1, x2] x [y1, y2] 内的最大值，无点时返回 NEG_INF
    T query(long long x1, long long y1, long long x2, long long y2) const {
        if (x1 > x2 || y1 > y2) return NEG_INF;
        return query_x(root_x, min_x, max_x, x1, x2, y1, y2);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 坐标范围开到 10^9 x 10^9
    DynamicMaxSegTree2D<long long> st(0, 1000000000LL, 0, 1000000000LL);

    st.update(100000, 200000, -10);
    st.update(500000000, 800000000, 42);
    st.update(1000000000, 1000000000, 99);

    // 查询 [0, 6e8] x [0, 9e8] 内的最大值：42
    cout << st.query(0, 0, 600000000LL, 900000000LL) << "\n";

    // 单点覆盖修改 (5e8, 8e8) 为 -5
    st.update(500000000, 800000000, -5);
    // 再次查询 [0, 6e8] x [0, 9e8] 内的最大值：-5
    cout << st.query(0, 0, 600000000LL, 900000000LL) << "\n";

    return 0;
}
