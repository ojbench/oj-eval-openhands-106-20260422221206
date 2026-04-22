#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; long long k;
    if (!(cin >> n >> k)) return 0;
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b; cin >> a >> b;
        if (a < 1 || a > n || b < 1 || b > n) return 0;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    // Iterative DFS to establish parent and traversal order
    stack<int> st;
    st.push(1);
    parent[1] = -1;
    while (!st.empty()) {
        int u = st.top(); st.pop();
        order.push_back(u);
        for (int v : g[u]) if (v != parent[u]) {
            if (parent[v] == 0) {
                parent[v] = u;
                st.push(v);
            }
        }
    }

    // If the graph is not connected (shouldn't happen per problem), handle gracefully
    if ((int)order.size() != n) {
        // Fill remaining nodes if any
        for (int i = 1; i <= n; ++i) if (parent[i] == 0) {
            parent[i] = -1;
            st.push(i);
            while (!st.empty()) {
                int u = st.top(); st.pop();
                order.push_back(u);
                for (int v : g[u]) if (v != parent[u]) {
                    if (parent[v] == 0) {
                        parent[v] = u;
                        st.push(v);
                    }
                }
            }
        }
    }

    vector<int> sz(n + 1, 0);
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        int s = 1;
        for (int v : g[u]) if (v != parent[u]) s += sz[v];
        sz[u] = s;
    }

    vector<int> ans;
    ans.reserve(n);
    for (int u = 1; u <= n; ++u) {
        int maxComp = n - sz[u];
        for (int v : g[u]) if (v != parent[u]) maxComp = max(maxComp, sz[v]);
        if (maxComp <= k) ans.push_back(u);
    }

    if (ans.empty()) {
        cout << "None\n";
    } else {
        sort(ans.begin(), ans.end(), greater<int>());
        for (size_t i = 0; i < ans.size(); ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
    return 0;
}
