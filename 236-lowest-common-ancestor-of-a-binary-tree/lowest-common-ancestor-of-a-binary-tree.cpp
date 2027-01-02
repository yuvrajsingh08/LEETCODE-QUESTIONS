class Solution {
public:
    static const int LOG = 18;

    unordered_map<TreeNode*, vector<TreeNode*>> up;
    unordered_map<TreeNode*, int> depth;

    void dfs(TreeNode* node, TreeNode* parent, int d) {
        if (!node) return;

        depth[node] = d;
        up[node].resize(LOG, nullptr);

        up[node][0] = parent;

        for (int i = 1; i < LOG; i++) {
            if (up[node][i - 1]) {
                up[node][i] = up[up[node][i - 1]][i - 1];
            }
        }

        dfs(node->left, node, d + 1);
        dfs(node->right, node, d + 1);
    }

    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        dfs(root, nullptr, 0);

        // Ensure p is the deeper node
        if (depth[p] < depth[q]) {
            swap(p, q);
        }

        // Step 1: Bring both nodes to the same depth
        int diff = depth[p] - depth[q];

        for (int i = LOG - 1; i >= 0; i--) {
            if (diff & (1 << i)) {
                p = up[p][i];
            }
        }

        // If q is an ancestor of p
        if (p == q) return p;

        // Step 2: Lift both nodes simultaneously
        for (int i = LOG - 1; i >= 0; i--) {
            if (up[p][i] != up[q][i]) {
                p = up[p][i];
                q = up[q][i];
            }
        }

        // Step 3: Return their common parent
        return up[p][0];
    }
};