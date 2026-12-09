#include <climits>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Edge {
 public:
  int v;
  int wt;

  Edge(int v, int wt) : v(v), wt(wt) {}
};

// Bellman-Ford finds single-source shortest distances with signed edge weights.
// INF means unreachable. -INF means a reachable negative cycle can be repeated
// before continuing to the destination, making the cost arbitrarily small.
// Each pass scans V adjacency lists and up to E edges. At most V passes are
// needed, followed by one traversal. Extra space is O(V).
void bellManFord(int src, const vector<vector<Edge>>& g, int V) {
  vector<long long> dist(V, LLONG_MAX);
  dist[src] = 0;

  // After pass k, dist[v] is the cheapest walk to v using at most k edges.
  // Read last pass's distances so each candidate adds exactly one edge.
  for (int pass = 1; pass < V; ++pass) {
    vector<long long> next = dist;
    for (int u = 0; u < V; ++u) {
      if (dist[u] == LLONG_MAX) continue;
      for (const Edge& edge : g[u]) {
        long long candidate = dist[u] + edge.wt;
        if (candidate < next[edge.v]) next[edge.v] = candidate;
      }
    }
    if (next == dist) break;
    dist.swap(next);
  }

  // A simple path uses at most V - 1 edges. A cheaper walk on pass V must
  // contain a negative cycle. Mark improved vertices, then their descendants.
  vector<bool> unbounded(V, false);
  queue<int> pending;
  for (int u = 0; u < V; ++u) {
    if (dist[u] == LLONG_MAX) continue;
    for (const Edge& edge : g[u]) {
      if (dist[u] + edge.wt < dist[edge.v] && !unbounded[edge.v]) {
        unbounded[edge.v] = true;
        pending.push(edge.v);
      }
    }
  }
  while (!pending.empty()) {
    int u = pending.front();
    pending.pop();
    for (const Edge& edge : g[u]) {
      if (!unbounded[edge.v]) {
        unbounded[edge.v] = true;
        pending.push(edge.v);
      }
    }
  }

  for (int v = 0; v < V; ++v) {
    if (v > 0) cout << ' ';
    if (unbounded[v]) cout << "-INF";
    else if (dist[v] == LLONG_MAX) cout << "INF";
    else cout << dist[v];
  }
  cout << '\n';
}

int main() {
  const int V = 7;
  vector<vector<Edge>> g(V);

  g[0].push_back(Edge(1, 2));
  g[0].push_back(Edge(2, 4));
  g[1].push_back(Edge(2, -4));
  g[1].push_back(Edge(4, -1));
  g[2].push_back(Edge(3, 2));
  g[3].push_back(Edge(4, 4));

  // The cycle 5 -> 6 -> 5 costs -1 each lap. Its only exit leads to 3.
  g[5].push_back(Edge(6, -2));
  g[6].push_back(Edge(5, 1));
  g[6].push_back(Edge(3, 1));

  cout << "Distances from 0 with an unreachable negative cycle\n";
  bellManFord(0, g, V);  // 0 2 -2 0 1 INF INF

  // Predict which distances change when 2 gains an edge to the cycle.
  // From the cycle, which vertices can you reach after taking one more lap?
  g[2].push_back(Edge(5, 3));
  cout << "Distances from 0 after adding 2 -> 5\n";
  bellManFord(0, g, V);  // 0 2 -2 -INF -INF -INF -INF
  return 0;
}
