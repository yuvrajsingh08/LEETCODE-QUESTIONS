class Solution {
public:
    int solveMem(vector<vector<int>>& matrix,int i, int j, vector<vector<int>>& dp) {
        // base case
        if( j == matrix.size() -1) return matrix[j][i];
        if(dp[j][i] != -1) return dp[j][i];
        // for i
        int op1 = matrix[j][i] + solveMem(matrix,i,j+1,dp);
        // for i+1
        int op2 = INT_MAX;
        if(i+1 < matrix[j].size())
          op2 = matrix[j][i] + solveMem(matrix,i+1,j+1,dp);
        // for i-1
        int op3 = INT_MAX;
        if(i-1 >= 0)
          op3 = matrix[j][i] + solveMem(matrix,i-1,j+1,dp);
        return dp[j][i] = min(op1,min(op2,op3));
    }
    
    int solveUsingTabSO(vector<vector<int>>& matrix) {
        // vector<vector<int>> dp(triangle.size()+1,vector<int>(triangle.size()+1,0));
        vector<int> curr(matrix[0].size(),0);
        vector<int> next(matrix[0].size(),0);
        for(int i=0; i<matrix[0].size(); i++) {
            next[i] =  matrix[matrix.size()-1][i];
            // cout<<next[i]<<" ";
        }

        for(int j=matrix.size()-2; j>=0; j--) {
            for(int i = matrix[j].size()-1; i>=0; i--) {
                int ans = 0;
                int op1 = matrix[j][i] + next[i];
                int op2 = INT_MAX;
                if(i+1 < next.size())
                  op2 = matrix[j][i] + next[i+1];
                int op3 = INT_MAX;
                if(i-1 >= 0)
                  op3 = matrix[j][i] + next[i-1];
                 
                ans =  min(op1,min(op2,op3));
                //  cout<<ans<<" ";
                curr[i] = ans;
            }
            // cout<<"update kr"<<endl;
            next = curr;
        }
        // return next[0];
        int ans = INT_MAX;
        for(int i=0; i<next.size(); i++) {
            if(next[i] == 0) continue;
            ans = min(ans,next[i]);
        }
        return ans;
    }

    int minFallingPathSum(vector<vector<int>>& matrix) {
        int ans = INT_MAX;
        vector<vector<int>> dp(matrix.size()+1,vector<int>(matrix[0].size()+1,-1));
        // for(int i=0; i<matrix[0].size(); i++) {
        //     cout<<" i ke liye "<<i<<endl;
        //    ans = min(ans,solveUsingTabSO(matrix));
        // }
        return solveUsingTabSO(matrix);
    }
};