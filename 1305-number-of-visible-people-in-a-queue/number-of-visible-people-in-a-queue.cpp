class Solution {
public:
    vector<int> canSeePersonsCount(vector<int>& heights) {
        int n = heights.size();
        stack<int> stk;
        vector<int> result(n, 0);
        for(int i=n-1; i>=0; i--) {
            int seePt = 0;
            while(!stk.empty() && heights[stk.top()] < heights[i]) {
                seePt++;
                stk.pop();
            }

            if(!stk.empty()) {
                seePt++;
            }

            result[i] = seePt;
            stk.push(i);
        }

        return result;
    }
};