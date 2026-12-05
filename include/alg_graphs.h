/******************************************************************************
 *  File: alg_graphs.h
 *
 *  A header file defining multiple graph-related classes. Implemenation is
 *  adapted from the implemenation of red Algorithms 4ed textbook which is
 *  available at https://algs4.cs.princeton.edu/code/.
 *v
 *  Last modified by: Abdulmalek Al-Gahmi
 *  Last modified on: Aug 24, 2025
 ******************************************************************************/

#ifndef _ADV_ALG_GRAPHS_H_
#define _ADV_ALG_GRAPHS_H_

#include <iostream>
#include <string>
#include <list>
#include <stack>
#include <vector>

/******************************************************************************
 *  Class: Graph
 *  A base graph class capturing what is common between undirected and directed
 *  classes.
 ******************************************************************************/
 class Graph
{
public:
  using Matrix = std::vector<std::vector<int>>;
  // Constructors
  Graph() = default;
  explicit Graph(Matrix);

  // Vertices and edges
  int V() const;
  int E() const;
  int edge_weight(int v, int w) const;
  std::string str() const;

  bool satisfies_triangle_inequality() const;
  
private:
  int _V = 0, _E = 0; // Number of vertices and edges
  Matrix _w;
  void validate_vertex(int v) const;
};

Graph::Matrix load_matrix(const std::string &path);
std::ostream &operator<<(std::ostream &out, const Graph &g);

#endif