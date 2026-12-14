class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        if(s.size() > t.size()) return false;
        if(s.size() == 1) return true;
        int n = s.size();
        int m = t.size();
        int i = 0, j=0;
        while(j < m && i < n) {
            // now have to calculate
            if(s[i] == t[j]) {
                i++;
                j++;
            } else {
                j++;
            }
        }
        if(i == n) return true; // means it is subsequence
        vector<int> prefix(n, -1);
        vector<int> suffix(n,-1);
        i=0;
        j=0;
        while(j < m && i < n) {
            // now have to calculate
            if(s[i] == t[j]) {
                prefix[i] = j;
                i++;
                j++;
            } else {
                j++;
            }
        }
        i=n-1;
        j=m-1;
        while(j >=0 && i >= 0) {
            // now have to calculate
            if(s[i] == t[j]) {
                suffix[i] = j;
                i--;
                j--;
            } else {
                j--;
            }
        }
        for(int i=0; i<n; i++) {
            // cout<<i<<" "<<prefix[i]<<" "<<suffix[i]<<endl;
        }
        bool isOk = false;
        for(int i=0; i<n; i++) {
            if(i==0) {
                // starting 
                // cout<<i<<" "<<suffix[i+1] <<endl;
                isOk |= suffix[i+1] > 0;
            }
            else if(i == n-1 && prefix[i-1] != -1) {
                //  cout<<i<<" || "<<prefix[i-1] <<endl;
                isOk |= prefix[i-1] < m-1;
            }
            else if(prefix[i-1] != -1 && suffix[i+1] != -1) {
                // cout<<i<<" "<<suffix[i+1]<<" "<<prefix[i-1]<<endl;
                isOk |= suffix[i+1] - prefix[i-1] > 1;
            }

        }

        return isOk;
    }
};