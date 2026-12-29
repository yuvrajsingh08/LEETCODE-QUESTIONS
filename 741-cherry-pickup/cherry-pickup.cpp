class Solution {
public:
    int solve(vector<vector<int>>& grid, int n, int r1, int c1, int r2, int c2) {
        if(r1 >= n || c1 >= n || r2 >= n || c2 >= n || grid[r1][c1] == -1 || grid[r2][c2] == -1)
        return INT_MIN;

        // if person 1 reached the bottom right, return what's in there (could be 1 or 0)
        if(r1 == n - 1 && c1 == n - 1)
        return grid[r1][c1];

        // if person 2 reached the bottom right, return what's in there (could be 1 or 0)
        if(r2 == n - 1 && c2 == n - 1)
        return grid[r2][c2];

        int cherries;
        // if both persons standing on the same cell, don't double count and return what's in this cell (could be 1 or 0)
        if(r1 == r2 && c1 == c2)
        cherries = grid[r1][c1];
        else
        // otherwise, number of cherries collected by both of them equals the sum of what's on their cells
        cherries = grid[r1][c1] + grid[r2][c2];

        // since each person of the 2 person can move only to the bottom or to the right, then the total number of cherries
        // equals the max of the following possibilities:
        //    P1     |      P2
        //   DOWN    |     DOWN
        //   DOWN    |     RIGHT
        //   RIGHT   |     DOWN
        //   RIGHT   |     RIGHT
        cherries += max({solve(grid, n, r1+1, c1, r2+1, c2), solve(grid, n, r1+1, c1, r2, c2+1), solve(grid, n, r1, c1+1, r2+1, c2), solve(grid, n, r1, c1+1, r2, c2+1)});

        return cherries;
    }
    
    int solveUsingDP(vector<vector<int>>& grid, int n, int r1, int c1, int r2, vector<vector<vector<int>>>& dp) {

        int c2 = r1 + c1 - r2; // simple as this (r1+c1) == (r2+c2)

        // Out of bounds or thorn encountered
        if (r1 >= n || c1 >= n || r2 >= n || c2 >= n ||
            grid[r1][c1] == -1 || grid[r2][c2] == -1) {
            return INT_MIN;
        }

        // Both persons reached the destination
        if (r1 == n - 1 && c1 == n - 1) {
            return grid[r1][c1];
        }

        // Already calculated
        if (dp[r1][c1][r2] != -1) {
            return dp[r1][c1][r2];
        }

        // Collect cherries without double counting
        int cherries = grid[r1][c1];

        if (r1 != r2 || c1 != c2) {
            cherries += grid[r2][c2];
        }

        // Four possible combinations of movements
        int op1 = solveUsingDP(grid, n, r1 + 1, c1, r2 + 1, dp);
        int op2 = solveUsingDP(grid, n, r1 + 1, c1, r2, dp);
        int op3 = solveUsingDP(grid, n, r1, c1 + 1, r2 + 1, dp);
        int op4 = solveUsingDP(grid, n, r1, c1 + 1, r2, dp);

        cherries += max({op1, op2, op3, op4});

        return dp[r1][c1][r2] = cherries;
    }

    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();

        vector<vector<vector<int>>> dp(
            n, vector<vector<int>>(
                n, vector<int>(n, -1)
            )
        );

        return max(0, solveUsingDP(grid, n, 0, 0, 0, dp));
    }
};