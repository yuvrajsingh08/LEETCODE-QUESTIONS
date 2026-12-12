class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long ans = 100000;
        long long first = INT_MIN;
        long long second = INT_MIN;
        for(auto num: nums) {
            int curr = abs(num);
            if(curr >= first) {
                second = first;
                first = curr;
            } else if(curr < first && curr > second) {
                second = curr;
            }
        }
        return ans*first*second;
    }
};