class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        vector<bool> visited(n, false);
        visited[0] = true;
        int visitedEdges = 1;

        int totalMinCost = 0;

        // Proceed till all edges are visited
        while (visitedEdges != n) {
            // traverse all node combinations
            // get *ANY* visited[u] and *ANY* unvisited[v]
            // --> This means an edge starting from a point in MST(visited pts)
            // --> and connecting to a point NOT in MST(unvisited pts)
            // --> From these get smallest COST point
            int nbr = -1;
            int minCost = INT_MAX;
            for (int u = 0; u < n; u++) {
                if (visited[u]) {
                    int ux = points[u][0], uy = points[u][1];
                    for (int v = 0; v < n; v++) {
                        if (!visited[v]) {
                            int vx = points[v][0], vy = points[v][1];
                            int cost = abs(ux - vx) + abs(uy - vy);
                            if (cost < minCost) {
                                minCost = cost;
                                nbr = v;
                            }
                        }
                    }
                }
            }

            // found 1 edge -> break out
            // start finding from next one
            if (nbr != -1) {
                // add this to MST
                visited[nbr] = true;
                visitedEdges++;
                totalMinCost += minCost;
            }
        }

        return totalMinCost;
    }
};