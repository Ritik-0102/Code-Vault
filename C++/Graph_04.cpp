// ## Problem: Minimum People in a Connection Chain

// You are given a social network of $n$ people numbered from $1$ to $n$, and a list of bidirectional connections represented as a 2D array `connections` where `connections[i] = [u, v]` indicates that person `u` and person `v` know each other directly.

// Given two people, `start` and `target`, find the **minimum number of people involved** in forming a connection chain from `start` to `target` (inclusive of both `start` and `target`).

// If `start` and `target` cannot be connected through any chain of people, return `-1`.

// ---

// ### Input Format

// * An integer `n` — the total number of people.
// * A 2D array `connections` of size $m \times 2$, where each element `[u, v]` represents a direct, two-way connection between person `u` and person `v`.
// * Two integers `start` and `target`.

// ### Output Format

// * Return a single integer representing the minimum number of people involved in connecting `start` to `target`, or `-1` if no path exists.

// ---

// ### Constraints

// * $1 \le n \le 10^5$
// * $0 \le \text{connections.length} \le 2 \times 10^5$
// * $\text{connections}[i].\text{length} == 2$
// * $1 \le u, v \le n$ and $u \neq v$
// * $1 \le \text{start}, \text{target} \le n$
// * There are no duplicate connections.

// ---

// ### Examples

// #### Example 1

// ```text
// Input:
// n = 5
// connections = [[1, 2], [1, 4], [2, 3], [3, 5], [4, 5]]
// start = 1, target = 5

// Output:
// 3

// ```

// **Explanation:** There are two paths from `1` to `5`: `1 -> 2 -> 3 -> 5` (4 people) and `1 -> 4 -> 5` (3 people). The minimum number of people involved is `3`.

// #### Example 2

// ```text
// Input:
// n = 4
// connections = [[1, 2], [3, 4]]
// start = 1, target = 4

// Output:
// -1

// ```

// **Explanation:** Person `1` and Person `4` are in separate disconnected groups, so no connection chain exists.

// #### Example 3

// ```text
// Input:
// n = 3
// connections = [[1, 2], [2, 3]]
// start = 2, target = 2

// Output:
// 1

// ```

// **Explanation:** `start` and `target` are the same person, so only `1` person is involved.

// ---


#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int minPersonsToConnect(int n, const vector<vector<int>>& connections, int start, int target) {
    if (start == target) return 1; // Change to 0 if counting only intermediate people

    // 1-indexed adjacency list
    vector<vector<int>> adj(n + 1);
    for (const auto& edge : connections) {
        adj[edge[0]].push_back(edge[1]);
        adj[edge[1]].push_back(edge[0]);
    }

    // BFS: queue stores {current_person, persons_involved_so_far}
    queue<pair<int, int>> q;
    vector<bool> visited(n + 1, false);

    q.push({start, 1});
    visited[start] = true;

    while (!q.empty()) {
        auto [curr, count] = q.front();
        q.pop();

        for (int neighbor : adj[curr]) {
            if (neighbor == target) {
                return count + 1; // Total people including start and target
            }
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push({neighbor, count + 1});
            }
        }
    }

    return -1; // No connection chain exists
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<int>> connections(m, vector<int>(2));
    for (int i = 0; i < m; ++i) {
        cin >> connections[i][0] >> connections[i][1];
    }

    int start, target;
    cin >> start >> target;

    cout << minPersonsToConnect(n, connections, start, target) << "\n";

    return 0;
}