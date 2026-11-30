class Solution {
public:
    int numDecodings(string s) { 
        // return recursive(s, 0);
        int n = s.size();
        vector<int> dp(n+1, -1); 
        return memoized(s, 0, dp);
    }

    int memoized(string& s, int i, vector<int>& dp) {
        int n = s.size();
        if (n == 0)
            return 0;
        if (s[0] == '0')
            return 0;
        if (i == n)
            return 1;

        if(dp[i] != -1) return dp[i];

        int sum = 0;
        // single char
        if (s[i] != '0') {
            sum += memoized(s, i + 1, dp);
        }

        if (i < n - 1) {
            // double chars
            if (s[i] == '1' || (s[i] == '2' && s[i + 1] <= '6')) {
                sum += memoized(s, i + 2, dp);
            }
        }

        return dp[i] = sum;
    }

    int recursive(string& s, int i) {
        int n = s.size();
        if (n == 0)
            return 0;
        if (s[0] == '0')
            return 0;
        if (i == n)
            return 1;

        int sum = 0;
        // single char
        if (s[i] != '0') {
            sum += recursive(s, i + 1);
        }

        if (i < n - 1) {
            // double chars
            if (s[i] == '1' || (s[i] == '2' && s[i + 1] <= '6')) {
                sum += recursive(s, i + 2);
            }
        }

        return sum;
    }
};