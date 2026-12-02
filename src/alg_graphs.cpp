/******************************************************************************
 *  File: all_graphs.cpp
 *
 *  An implementation file of multiple graph-related classes. Implemenation is
 *  adapted from the implemenation of red Algorithms 4ed textbook which is
 *  available at https://algs4.cs.princeton.edu/code/.
 *
 *  Last modified by: Abdulmalek Al-Gahmi
 *  Last modified on: Aug 24, 2025
 ******************************************************************************/

#include <algorithm>
#include <sstream>
#include <stdexcept>
#include "alg_graphs.h"

/******************************************************************************
 *  Class: Graph
 *  A base graph class capturing what is common between undirected and directed
 *  classes.
 ******************************************************************************/
void Graph::validate_vertex(int v) const
{
  if (v < 0 || v > _V)
  {
    throw std::runtime_error("vertex " + std::to_string(v) + " is not between 0 and " + std::to_string(_V - 1));
  }
}

// void Graph::copy_graph(const Graph &g)
// {
//   V(g.V());
//   _E = g.E();

//   for (int v = 0; v < _V; v++)
//   {
//     for (int w : g.adj(v))
//     {
//       _adj[v].push_back(w);
//     }
//   }
// }

// Constructors
Graph::Graph(std::vector<std::vector<int>> adj_matrix) : _V(adj_matrix.size()), _w(adj_matrix)
{
  for (int i = 0; i < _V; ++i)
  {
    if ((int)_w[i].size() != _V)
      throw std::runtime_error("matrix must be square");
    if (_w[i][i] != 0)
      throw std::runtime_error("diagonal must be 0");
    for (int j = i + 1; j < _V; ++j)
      if (_w[i][j] != _w[j][i])
        throw std::runtime_error("matrix must be symmetric");
  }
}

// // copy constructor and operator
// Graph::Graph(const Graph &g) : _V(0)
// {
//   copy_graph(g);
// }

// Graph &Graph::operator=(const Graph &g)
// {
//   if (this != &g)
//   {
//     delete[] _adj;
//     _V = 0;
//     copy_graph(g);
//   }

//   return *this;
// }

// // Move constructor and operator
// Graph::Graph(Graph &&g) noexcept : _V(g._V), _E(g._E), _adj(g._adj)
// {
//   g._V = 0;
//   g._E = 0;
//   g._adj = nullptr;
// }

// Graph &Graph::operator=(Graph &&g) noexcept
// {
//   delete[] _adj;
//   _V = g._V;
//   _E = g._E = 0;
//   _adj = g._adj;

//   g._V = 0;
//   g._E = 0;
//   g._adj = nullptr;

//   return *this;
// }

// Vertices and edges
int Graph::V() const { return _V; }

// void Graph::V(int V)
// {
//   if (_V != 0 && _V != V)
//   {
//     throw std::runtime_error("Cannot change the number of vertices of an existing graph");
//   }

//   _V = V;
//   _adj = new std::list<int>[V];
//   //_weights = new std::list<int>[V];
// }

int Graph::E() const { return _E; }

int Graph::edge_weight(int v, int w) const
{
  validate_vertex(v);
  validate_vertex(w);
  return _w[v][w];
}

// std::list<int> Graph::adj(int v) const
// {
//   validate_vertex(v);
//   return _adj[v];
// }

// bool Graph::is_directed() const { return false; }

// int Graph::degree(int v) const
// {
//   return this->adj(v).size();
// }

// Adding/removing edges
// void Graph::add_edge(int v, int w, int weight)
// {
//   validate_vertex(v);
//   validate_vertex(w);
//   _E++;
//   _adj[v].push_back(w);
//   _weights[{v, w}].push_back(weight);
//   _adj[w].push_back(v);
// \}

// void Graph::remove_edge(int v, int w)
// {
//   validate_vertex(v);
//   validate_vertex(w);
//   auto &v_list = this->_adj[v];
//   auto it = std::find(v_list.begin(), v_list.end(), w);
//   v_list.erase(it);

//   auto w_list = this->_adj[w];
//   it = std::find(w_list.begin(), w_list.end(), v);
//   w_list.erase(it);
//   this->_E--;
// }

// Input/output
std::string Graph::str() const
{
  std::ostringstream sout;
  sout << *this;
  return sout.str();
}

#include <iomanip>

std::ostream &operator<<(std::ostream &out, const Graph &g)
{
  const int w = 8;

  out << std::setw(4) << " ";
  for (int j = 0; j < g.V(); j++)
    out << std::setw(w) << j;
  out << std::endl;

  for (int i = 0; i < g.V(); i++)
  {
    out << std::setw(4) << i;
    for (int j = 0; j < g.V(); j++)
      out << std::setw(w) << g.edge_weight(i, j);
    out << std::endl;
  }
  return out;
}
// std::istream &operator>>(std::istream &in, Graph &g)
// {
//   std::string line;
//   while (std::getline(in, line))
//   {
//     if (g._V == 0)
//     {
//       g.V(std::stoi(line));
//     }
//     else
//     {
//       std::istringstream ss(line);

//       int v;
//       ss >> v;
//       char colon;
//       ss >> colon;
//       int w;
//       while (ss >> w)
//       {
//           g._E++;
//           g._adj[v].push_back(w);
//       }
//     }
//   }

//   return in;
// }

// Clean up
// Graph::~Graph() noexcept
// {
//   delete[] _adj;
// }