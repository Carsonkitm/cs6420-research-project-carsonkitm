#ifndef _ADV_ALG_TSP_H_
#define _ADV_ALG_TSP_H_

#include <vector>
#include "alg_graphs.h"

namespace tsp
{

  struct Edge
  {
    int u, v;
    int weight;

    bool operator<(const Edge &other) const
    {
      return weight < other.weight;
    }
  };

  struct TspResult
  {
    int length = 0;
    std::vector<int> tour;
  };

  std::vector<Edge> minimum_spanning_tree(const Graph &g);

  std::vector<int> find_odd_degree_vertices(const std::vector<Edge> &mst, int n);
  std::vector<Edge> min_weight_matching(const Graph &g, const std::vector<int> &odd);
  std::vector<int> eulerian_circuit(const std::vector<Edge> &edges, int n);
  TspResult shortcut(const Graph &g, const std::vector<int> &circuit);
  TspResult nearest_neighbor(const Graph &g);
} // namespace tsp

#endif