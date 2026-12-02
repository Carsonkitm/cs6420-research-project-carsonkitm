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
#include <cassert>

/******************************************************************************
 *  Class: Graph
 *  A base graph class capturing what is common between undirected and directed
 *  classes.
 ******************************************************************************/
class Graph
{
protected:
  int _V = 0, _E = 0; // Number of vertices and edges
  std::list<int> *_weights = nullptr;
  std::list<int> *_adj = nullptr;
  void validate_vertex(int v) const;
  void copy_graph(const Graph &g);

public:
  // Constructors
  Graph() = default;
  explicit Graph(int V);

  // Copy constructor and operator
  Graph(const Graph &);
  Graph &operator=(const Graph &);

  // Move constructor and operator
  Graph(Graph &&) noexcept;
  Graph &operator=(Graph &&) noexcept;

  // Vertices and edges
  int V() const;
  virtual void V(int v);
  int E() const;
  bool edge(int v, int w) const;
  int edge_weight(int v, int w) const;
  std::list<int> adj(int v) const;

  // virtual bool is_directed() const;

  // Degrees
  virtual int degree(int v) const;

  // Adding/removing
  virtual void add_edge(int v, int w, int weight = 0);
  virtual void remove_edge(int v, int w);

  // Input/output
  virtual std::string str() const;
  friend std::ostream &operator<<(std::ostream &out, const Graph &g);
  friend std::istream &operator>>(std::istream &in, Graph &g);

  // Clean up
  virtual ~Graph() noexcept;
};

/******************************************************************************
 *  Class: DepthFistSearch
 *  A class implementing the depth first search algorithm
 ******************************************************************************/
enum class Color
{
  White,
  Grey,
  Black
};
std::ostream &operator<<(std::ostream &out, Color &c);

struct VertexAttribute
{
  int parent = -1;
  Color color = Color::White;
  int time[2] = {0, 0};
  int component = 0;
};

class DepthFirstSearch
{
private:
  Graph &g;
  VertexAttribute *v_attributes;
  int time = 0;
  int c_count = 0; // Components count
  std::list<int> pre, post;

public:
  DepthFirstSearch(Graph &g);
  DepthFirstSearch(Graph &g, int s);
  DepthFirstSearch(Graph &g, std::list<int> &sources);

  void dfs(int u);

  int component(int v);
  int components_count();

  std::stack<int> path_to(int v);
  bool reachable(int v);

  const std::list<int> &in_preorder();
  const std::list<int> &in_postorder();
  std::stack<int> in_reverse_postorder();

  void show_in_preorder(std::ostream &out);
  void show_in_postorder(std::ostream &out);
  void show_in_reverse_postorder(std::ostream &out);

  std::string str() const;

  ~DepthFirstSearch() noexcept;
};

#endif
