#include <vector>
#include <utility>

#include "alg_tsp.h"
#include "alg_uf.h"

/// @brief All functions required to complete the Christofides TSP approximation. As well as a simple NN approach to compare against.
namespace tsp
{

  /// @brief find minimum spanning tree using Kruskals algorithm.
  /// @param g 
  /// @return 
  std::vector<Edge> minimum_spanning_tree(const Graph &g)
  {
    std::vector<Edge> edges;
    // create list of edges and weights
    for (int i = 0; i < g.V(); i++)
    {
      for (int j = i + 1; j < g.V(); j++)
      {
        edges.push_back({i, j, g.edge_weight(i, j)});
      }
    }

    std::sort(edges.begin(), edges.end());

    //use weighted quick union find with path compression to create mst
    PCWQuickUF uf(g.V());
    std::vector<Edge> mst;
    for (const Edge &e : edges)
    {
      if (uf.connected(e.u, e.v))
        continue;
      uf._union(e.u, e.v);
      mst.push_back(e);
      if ((int)mst.size() == g.V() - 1)
        break;
    }
    return mst;
  }

  /// @brief find all odd degree vertices
  /// @param mst 
  /// @param n 
  /// @return 
  std::vector<int> find_odd_degree_vertices(const std::vector<Edge> &mst, int n)
  {
    std::vector<int> degree(n, 0);
    for (const Edge &e : mst)
    {
      degree[e.u]++;
      degree[e.v]++;
    }

    std::vector<int> odd_degree_vertices;
    for (int v = 0; v < n; v++)
    {
      if (degree[v] % 2 == 1)
      {
        odd_degree_vertices.push_back(v);
      }
    }
    return odd_degree_vertices;
  }

  /// @brief Bitmask dynamic programming approach to finding minimum weight matching of odd vertices 
  /// @param g 
  /// @param odd 
  /// @return 
  std::vector<Edge> min_weight_matching(const Graph &g, const std::vector<int> &odd)
  {
    int k = odd.size();
    // not yet found mark
    const int INF = std::numeric_limits<int>::max() / 2;

    int all_paired = (1 << k) - 1;

    std::vector<int> best(1 << k, INF);
    std::vector<int> prev_mask(1 << k, -1);
    std::vector<std::pair<int, int>> pair_used(1 << k);
    best[0] = 0;

    for (int mask = 0; mask < all_paired; mask++)
    {
      //not yet found
      if (best[mask] == INF)
        continue;

      int i = 0;
      // get lowest unpaired vertex
      while (mask & (1 << i))
        i++;

      //try every other vertex as i's partner
      for (int j = i + 1; j < k; j++)
      {
        if (mask & (1 << j))
          continue;
        int next = mask | (1 << i) | (1 << j);
        int cost = best[mask] + g.edge_weight(odd[i], odd[j]);
        // keep only the cheapest pair
        if (cost < best[next])
        {
          best[next] = cost;
          prev_mask[next] = mask;
          pair_used[next] = {i, j};
        }
      }
    }

    // walk backwards from the end result to create the matching
    std::vector<Edge> result;
    for (int mask = all_paired; mask != 0; mask = prev_mask[mask])
    {
      auto [i, j] = pair_used[mask];
      result.push_back({odd[i], odd[j], g.edge_weight(odd[i], odd[j])});
    }
    return result;
  }

  /// @brief find a circuit where every edge is visited once.
  /// @param edges 
  /// @param n 
  /// @return 
  std::vector<int> eulerian_circuit(const std::vector<Edge> &edges, int n)
  {

    std::vector<std::vector<std::pair<int, int>>> adj(n);
    for (int i = 0; i < (int)edges.size(); i++)
    {
      adj[edges[i].u].push_back({edges[i].v, i});
      adj[edges[i].v].push_back({edges[i].u, i});
    }

    std::vector<bool> used(edges.size(), false);
    std::vector<size_t> next(n, 0);

    std::vector<int> stack, circuit;
    stack.push_back(edges[0].u);

    while (!stack.empty())
    {
      int v = stack.back();

      while (next[v] < adj[v].size() && used[adj[v][next[v]].second])
        ++next[v];

      if (next[v] == adj[v].size())
      {
        circuit.push_back(v);
        stack.pop_back();
      }
      else
      {
        auto [w, idx] = adj[v][next[v]];
        used[idx] = true;
        stack.push_back(w);
      }
    }
    return circuit;
  }

  /// @brief turn the eulerian circuit into minimum weight tour, skipping any repeating vertices
  /// @param g 
  /// @param circuit 
  /// @return 
  TspResult shortcut(const Graph &g, const std::vector<int> &circuit)
  {
    std::vector<bool> seen(g.V(), false);
    std::vector<int> tour;
    int length = 0;

    for (int v : circuit)
    {
      if (seen[v])
        continue;
      seen[v] = true;
      if (!tour.empty())
        length += g.edge_weight(tour.back(), v);
      tour.push_back(v);
    }

    length += g.edge_weight(tour.back(), tour.front());
    tour.push_back(tour.front());
    return {length, tour};
  }

  TspResult nearest_neighbor(const Graph &g)
  {
    int start = 0;
    int n = g.V();
    std::vector<bool> visited(n, false);
    std::vector<int> tour;
    int length = 0;

    int cur = start;
    visited[cur] = true;
    tour.push_back(cur);

    for (int step = 1; step < n; ++step)
    {
      int next = -1;
      int best = std::numeric_limits<int>::max();
      for (int v = 0; v < n; ++v)
      {
        if (!visited[v] && g.edge_weight(cur, v) < best)
        {
          best = g.edge_weight(cur, v);
          next = v;
        }
      }
      visited[next] = true;
      tour.push_back(next);
      length += best;
      cur = next;
    }

    length += g.edge_weight(cur, start);
    tour.push_back(start);
    return {length, tour};
  }

} // end tsp
