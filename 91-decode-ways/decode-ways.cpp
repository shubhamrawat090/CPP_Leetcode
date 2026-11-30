class Solution {
public:
    int numDecodings(string s) {
        // return recursive(s, 0);
        int n = s.size();
        // vector<int> dp(n+1, -1);
        // return memoized(s, 0, dp);
        // return tabulate(s);
        return spaceOptimized(s);
    }

    int spaceOptimized(string s) {
        int n = s.size();
        if (n == 0)
            return 0;
        if (s[0] == '0')
            return 0;

        int next = 1, nextNext = 1;

        for (int i = n - 1; i >= 0; i--) {
            int curr = 0;

            // single digit
            if (s[i] != '0') {
                curr += next;
            }

            if (i < n - 1) {
                // double digits
                if (s[i] == '1' || (s[i] == '2' && s[i+1] <= '6')) {
                    curr += nextNext;
                }
            }
            
            nextNext = next;
            next = curr;
        }

        return next;
    }

    int tabulate(string s) {
        int n = s.size();

        vector<int> dp(n + 1, 0);

        if (n == 0)
            return 0;
        if (s[0] == '0')
            return 0;

        dp[n] = 1;
        for (int i = n - 1; i >= 0; i--) {
            int sum = 0;

            // single digit
            if (s[i] != '0') {
                sum += dp[i + 1];
            }

            if (i < n - 1) {
                // double digits
                if (s[i] == '1' || (s[i] == '2' && s[i+1] <= '6')) {
                    sum += dp[i + 2];
                }
            }

            dp[i] = sum;
        }

        // for(int v: dp) cout<<v<<" ";

        return dp[0];
    }

    int memoized(string& s, int i, vector<int>& dp) {
        int n = s.size();
        if (n == 0)
            return 0;
        if (s[0] == '0')
            return 0;
        if (i == n)
            return 1;

        if (dp[i] != -1)
            return dp[i];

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