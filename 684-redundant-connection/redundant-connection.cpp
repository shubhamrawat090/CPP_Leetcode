class Solution {
    struct DSU {
        vector<int> parent;
        vector<int> rank;

        DSU(int n) {
            parent.resize(n + 1, 0);
            rank.resize(n + 1, 0);

            for (int i = 0; i <= n; i++) {
                parent[i] = i;
            }
        }

        int find(int u) {
            if (parent[u] == u)
                return u;
            return parent[u] = find(parent[u]);
        }

        void unionByRank(int u, int v) {
            int pu = find(u), pv = find(v);
            if(pu == pv) return; // already connected
            
            if (rank[pu] == rank[pv]) {
                // v goes to u
                parent[pv] = pu;
                rank[pu]++;
            } 
            // Smaller always goes to larger -> so that rank is not affected
            else if (rank[pu] < rank[pv]) {
                // u goes to v
                parent[pu] = pv;
            } else {
                // v goes to u
                parent[pv] = pu;
            }
        }
    };

public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        DSU dsu(n);

        vector<int> ans;

        for (auto& edge : edges) {
            int u = edge[0], v = edge[1];
            if (dsu.find(u) == dsu.find(v)) {
                // if both already belong to same group then these are redundant
                // edges
                ans = edge;
            } else {
                dsu.unionByRank(u, v);
            }
        }

        return ans;
    }
};