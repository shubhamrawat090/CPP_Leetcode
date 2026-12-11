class Solution {
public:
    int findTheWinner(int n, int k) {
        // [0] 1 2 3 4
        // 0 1 [3] 4    ==> [0] 1 2 3 convert this to left one
        // vector<int> dp(n+1, -1);
        // return memoized(n, k, dp) + 1; // convert 0 to 1-based indexing
        // return recursive(n, k) + 1; // convert 0 to 1-based indexing
        // return tabulate(n, k);
        return spaceOptimized(n, k);
    }

    int spaceOptimized(int n, int k) {
        int prev = 0;
        for (int i = 2; i <= n; i++) {
            int curr = (prev + k) % i;
            prev = curr;
        }
        return prev + 1;
    }

    int tabulate(int n, int k) {
        vector<int> dp(n + 1, 0);
        dp[1] = 0;
        for (int i = 2; i <= n; i++) {
            int smallerRes = dp[i - 1];
            dp[i] = (smallerRes + k) % i;
        }
        return dp[n] + 1;
    }

    int memoized(int n, int k, vector<int>& dp) {
        if (n == 1)
            return 0;

        if (dp[n] != -1)
            return dp[n];

        int smallerRes =
            memoized(n - 1, k, dp); // starting from 0 who is winner for n-1 set
        // conversion
        return dp[n] = (smallerRes + k) % n;
    }

    int recursive(int n, int k) {
        if (n == 1)
            return 0;

        int smallerRes =
            recursive(n - 1, k); // starting from 0 who is winner for n-1 set
        // conversion
        return (smallerRes + k) % n;
    }
};