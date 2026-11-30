#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

const int INF = 1e9;

// Function to solve TSP using Dynamic Programming + Bitmasking
int tsp(int mask, int pos, int n, const vector<vector<int>>& dist, vector<vector<int>>& dp) {
    // Base case: All cities have been visited (mask has all bits set to 1)
    if (mask == (1 << n) - 1) {
        return dist[pos][0]; // Return cost to go back to starting city (0)
    }

    // Return already computed state
    if (dp[mask][pos] != -1) {
        return dp[mask][pos];
    }

    int ans = INF;

    // Try visiting every unvisited city
    for (int city = 0; city < n; city++) {
        if ((mask & (1 << city)) == 0) { // If city is not visited
            int newAns = dist[pos][city] + tsp(mask | (1 << city), city, n, dist, dp);
            ans = min(ans, newAns);
        }
    }

    return dp[mask][pos] = ans;
}

int main() {
    int n;
    cout << "Enter the number of cities: ";
    cin >> n;

    vector<vector<int>> dist(n, vector<int>(n));
    cout << "Enter the cost adjacency matrix (" << n << "x" << n << "):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> dist[i][j];
        }
    }

    // DP table initialized with -1
    vector<vector<int>> dp(1 << n, vector<int>(n, -1));

    // Start from city 0, so initial mask is 1 (binary 000...1)
    int minCost = tsp(1, 0, n, dist, dp);

    cout << "\nMinimum Travelling Cost: " << minCost << endl;

    return 0;
}
