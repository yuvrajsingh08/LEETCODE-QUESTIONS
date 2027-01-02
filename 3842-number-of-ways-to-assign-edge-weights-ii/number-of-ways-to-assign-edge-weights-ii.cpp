class Solution {
public:
    static const int LOG = 18;
    static const int MOD = 1e9 + 7;

    vector<vector<int>> adj, up;
    vector<int> depth;

    void dfs(int node, int parent, int d) {
        depth[node] = d;
        up[node][0] = parent;

        for (int i = 1; i < LOG; i++) {
            if(up[node][i - 1] != 0)
            up[node][i] = up[up[node][i - 1]][i - 1];
        }

        for (auto child : adj[node]) {
            if (child != parent) {
                dfs(child, node, d + 1);
            }
        }
    }

    int findLCA(int p, int q) {
        // Ensure p is the deeper node
        if (depth[p] < depth[q]) {
            swap(p, q);
        }

        int diff = depth[p] - depth[q];

        // Bring both nodes to the same depth
        for (int i = LOG - 1; i >= 0; i--) {
            if (diff & (1 << i)) {
                p = up[p][i];
            }
        }

        if (p == q) return p;

        // Lift both nodes simultaneously
        for (int i = LOG - 1; i >= 0; i--) {
            if (up[p][i] != up[q][i]) {
                p = up[p][i];
                q = up[q][i];
            }
        }

        return up[p][0];
    }

    vector<int> assignEdgeWeights(vector<vector<int>>& edges,
                                  vector<vector<int>>& queries) {
        int n = edges.size() + 1;

        adj.resize(n + 1);
        up.resize(n + 1, vector<int>(LOG, 0));
        depth.resize(n + 1, 0);

        // Build adjacency list
        for (auto &e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        // Binary lifting preprocessing
        dfs(1, 0, 0);

        // Precompute powers of 2
        vector<int> power(n, 1);

        for (int i = 1; i < n; i++) {
            power[i] = (2LL * power[i - 1]) % MOD;
        }

        vector<int> ans;

        for (auto &query : queries) {
            int p = query[0];
            int q = query[1];

            int lca = findLCA(p, q);

            // Number of edges between p and q
            int d = depth[p] + depth[q] - 2 * depth[lca];

            if (d == 0) {
                ans.push_back(0);
            } else {
                // simple total possiblity -> 2^n (half odd and half even) so 2^(n-1) odd
                ans.push_back(power[d - 1]);
            }
        }

        return ans;
    }
};