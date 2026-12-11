class Solution {
    struct DSU {
        vector<int> parent, size;

        DSU(int n) {
            parent.resize(n, 0);
            size.resize(n, 0);
            for(int i=0; i<n; i++) {
                parent[i] = i;
            }
        }

        int find(int u) {
            if(parent[u] == u) return u;
            return parent[u] = find(parent[u]);
        }

        void unionBySize(int u, int v) {
            int pu = find(u), pv = find(v);

            if(size[pu] == size[pv]) {
                parent[pv] = pu;
                size[pu] += size[pv];
            } else if(size[pv] > size[pu]) {
                parent[pu] = pv;
                size[pv] += size[pu];
            } else {
                parent[pv] = pu;
                size[pu] += size[pv];
            }
        }
    };

public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        // [
        //     [1,1,0],
        //     [1,1,0],
        //     [0,0,1]
        // ]
        int n = isConnected.size();
        DSU dsu(n);

        for(int i=0; i<n; i++) {
            for(int j=0; j<n; j++) {
                if(isConnected[i][j] == 1) {
                    // i, j nodes have an edge
                    dsu.unionBySize(i, j);
                }
            }
        }

        // NOTE: Here find(i) should be called otherwise path compression won't happen for all nodes
        unordered_set<int> uniqueParents;
        for(int i=0; i<n; i++) {
            int parent = dsu.find(i);
            uniqueParents.insert(parent);
        }

        // // Debug
        // for(int v: dsu.parent) {
        //     cout<<v<<" ";
        // }
        return uniqueParents.size();
    }
};