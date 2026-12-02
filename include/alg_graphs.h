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
private:
  int _V = 0, _E = 0; // Number of vertices and edges
  std::vector<std::vector<int>> _w;
  void validate_vertex(int v) const;
  // void copy_graph(const Graph &g);

public:
  // Constructors
  Graph() = default;
  explicit Graph(std::vector<std::vector<int>>);

  // Copy constructor and operator
  // Graph(const Graph &);
  // Graph &operator=(const Graph &);

  // Move constructor and operator
  // Graph(Graph &&) noexcept;
  // Graph &operator=(Graph &&) noexcept;

  // Vertices and edges
  int V() const;
  // virtual void V(int v);
  int E() const;
  int edge_weight(int v, int w) const;
  // std::list<int> adj(int v) const;

  // virtual bool is_directed() const;

  // Degrees
  // int degree(int v) const;

  // Adding/removing
  // virtual void add_edge(int v, int w, int weight = 0);
  // virtual void remove_edge(int v, int w);

  // Input/output
  std::string str() const;
  
  // Clean up
  // virtual ~Graph() noexcept;
};

std::ostream &operator<<(std::ostream &out, const Graph &g);
#endif