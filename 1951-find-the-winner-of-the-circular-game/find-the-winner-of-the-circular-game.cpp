class Solution {
public:
    int findTheWinner(int n, int k) {
        // [0] 1 2 3 4
        // 0 1 [3] 4    ==> [0] 1 2 3 convert this to left one
        return recursive(n, k) + 1; // convert 0 to 1-based indexing
    }

    int recursive(int n, int k) {
        if(n == 1) return 0;

        int smallerRes = recursive(n-1, k); // starting from 0 who is winner for n-1 set
        // conversion
        return (smallerRes + k) % n;
    }
};