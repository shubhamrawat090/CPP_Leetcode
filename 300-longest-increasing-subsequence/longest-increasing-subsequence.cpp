class Solution {
    int LIMIT_MIN = -10000;
    int LIMIT_MAX = 10000;
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> dp(n+1, vector<int>((2 * (LIMIT_MAX + 1)) + 1, -1));
        return memoized(nums, 0, LIMIT_MIN - 1, dp);
        // return recursive(nums, 0, LIMIT_MIN);
    }

    int memoized(vector<int>& nums, int i, int lastElem, vector<vector<int>>& dp) {
        int n = nums.size();
        if(i == n) return 0;

        // + LIMIT_MAX + 1 is to max range from -inf -> inf ===> 0 -> 2*inf
        // for positive indices
        if(dp[i][lastElem + LIMIT_MAX + 1] != -1) {
            return dp[i][lastElem + LIMIT_MAX + 1];
        }

        // take
        int take = 0;
        if(nums[i] > lastElem) {
            take = 1 + memoized(nums, i+1, nums[i], dp);
        }

        // not take
        int notTake = memoized(nums, i+1, lastElem, dp);

        return dp[i][lastElem + LIMIT_MAX + 1] = max(take, notTake);
    }

    int recursive(vector<int>& nums, int i, int lastElem) {
        int n = nums.size();
        if(i == n) return 0;

        // take
        int take = 0;
        if(nums[i] > lastElem) {
            take = 1 + recursive(nums, i+1, nums[i]);
        }

        // not take
        int notTake = recursive(nums, i+1, lastElem);

        return max(take, notTake);
    }
};