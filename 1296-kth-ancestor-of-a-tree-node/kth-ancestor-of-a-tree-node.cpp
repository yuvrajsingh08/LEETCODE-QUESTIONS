class TreeAncestor {
public:
    vector<vector<int>> ancestorTable;
    int rows;
    int cols;
    TreeAncestor(int n, vector<int>& parent) {
        rows = n;
        cols = log2(n)+1;
        ancestorTable.resize(rows, vector<int>(cols, -1));
        for(int i=0; i<n; i++) {
            ancestorTable[i][0] = parent[i];
        }
        for(int j = 1; j < cols; j++) { //O(log(n))
            for(int node = 0; node < n; node++) {
                if(ancestorTable[node][j-1] != -1) {
                    ancestorTable[node][j] = ancestorTable[ ancestorTable[node][j-1] ][j-1];
                }
            }
        }
    }
    
    int getKthAncestor(int node, int k) {
        for(int j = 0; j < cols; j++) { //O(log(n))
            if(k & (1 << j)) { //jth bit is set so we can take 2^j wala jump
                node = ancestorTable[node][j];

                if(node == -1)
                    return -1;
            }
        }

        return node;
    }
};


// ancestor[i][j] = ancestor[ancestor[i][j-1]][j-1], when ancestor[i][j-1] != -1

// The idea is that we can reach (2^j)th ancestor of node i, by making 2 jumps of size (2^(j-1)), that is (2^j) = (2^(j-1)) + (2^(j-1)). After the first jump from node i, we will reach ancestor[i][j-1] and after the 2nd jump from node ancestor[i][j-1], we will reach ancestor[ancestor[i][j-1]][j-1]

/**
 * Your TreeAncestor object will be instantiated and called as such:
 * TreeAncestor* obj = new TreeAncestor(n, parent);
 * int param_1 = obj->getKthAncestor(node,k);
 */