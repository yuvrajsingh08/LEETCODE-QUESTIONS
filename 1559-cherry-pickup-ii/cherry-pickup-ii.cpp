class Solution {
public:
    int solveUsingMem(vector<vector<int>>& grid, int r, int c1, int c2,
                      int row, int col, vector<vector<vector<int>>>& dp) {

        if(c1 < 0 || c2 < 0 || c1 >= col || c2 >= col)
            return INT_MIN;

        if(r == row - 1) {
            if(c1 == c2)
                return grid[r][c1];
            else
                return grid[r][c1] + grid[r][c2];
        }

        if(dp[r][c1][c2] != -1)
            return dp[r][c1][c2];

        int ans = grid[r][c1];

        if(c1 != c2)
            ans += grid[r][c2];

        int op = 0;

        for(int x1 = -1; x1 <= 1; x1++) {
            for(int x2 = -1; x2 <= 1; x2++) {

                op = max(op, solveUsingMem(
                    grid, r + 1, c1 + x1, c2 + x2,
                    row, col, dp
                ));
            }
        }

        return dp[r][c1][c2] = ans + op;
    }
    int solve(vector<vector<int>>& grid, int r, int c1, int c2, int row, int col) {
        if(c1 < 0 || c2 < 0 || c1 >= col || c2 >= col) return INT_MIN;
        if(r == row-1) {
            if(c1 == c2) return grid[r][c1];
            else return grid[r][c1] + grid[r][c2];
        }

        int ans = grid[r][c1];
        if(c1 != c2) ans += grid[r][c2];
        // 3*3 is 9 oh my god!
        int op = 0;
        for(int x1 = -1; x1 < 2; x1++) {
            for(int x2 = -1; x2 < 2; x2++) {
                // now 
                op = max(op, solve(grid, r+1,c1+x1, c2+x2, row, col));
            }
        }
        return ans + op;
    }
    int cherryPickup(vector<vector<int>>& grid) {
        int row = grid.size();
        int col = grid[0].size();
        // return solve(grid, 0,0, col-1, row, col);
        vector<vector<vector<int>>> dp(
            row, vector<vector<int>>(col, vector<int>(col, -1))
        );

        return solveUsingMem(grid, 0, 0, col - 1, row, col, dp);
    }
};