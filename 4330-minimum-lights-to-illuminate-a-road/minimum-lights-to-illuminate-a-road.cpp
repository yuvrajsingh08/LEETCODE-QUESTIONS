class Solution {
public:
    int minLights(vector<int>& lights) {
        vector<vector<int>> range;
        int n = lights.size();
        for(int i=0; i<n; i++) {
            int v = lights[i];
            // cout<<i<<"--"<<endl;
            if(v == 0) continue;
            int x = max(0, i-v);
            int y = min(n-1, i+v);
            range.push_back({x,y});
            // cout<<v<<endl;
            
        }
        if(range.size() == 0) return ceil(n*1.0/3);
        sort(range.begin(), range.end());
        int ans = 0;
        int i=0,j=1;
        if(range[0][0] != 0) {
            int x = range[0][0];
            ans += ceil(x*1.0/3);
        }
        while(j<range.size()) {
            // cout<<range[i][0]<<endl;
            if(range[i][1] >= range[j][0]) {
                // means overlapp then
                range[j][0] = min(range[j][0], range[i][0]);
                range[j][1] = max(range[i][1], range[j][1]);
            } else {
                int x = range[j][0] - range[i][1] -1;
                ans += ceil(x*1.0/3);
            }
            i++;
            j++;

        }

        if(range[range.size()-1][1] != n-1) {
            int x = n - range[range.size()-1][1] - 1;
            ans += ceil(x*1.0/3);
        }
        return ans;
    }
};