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
#include <fstream>
#include <stdexcept>
#include <numeric>
#include <iomanip>
#include "alg_graphs.h"
#include "alg_uf.h"

/******************************************************************************
 *  Class: Graph
 *  A repurposed graph class representing a weighted non directional graph.
 ******************************************************************************/

/// @brief existing from previous graph implementation, verifies that vertex is within bounds
/// @param v 
void Graph::validate_vertex(int v) const
{
  if (v < 0 || v > _V)
  {
    throw std::runtime_error("vertex " + std::to_string(v) + " is not between 0 and " + std::to_string(_V - 1));
  }
}

/// @brief graph constructor, ensures format of matrix is valid for TSP
/// @param adj_matrix 
Graph::Graph(Matrix adj_matrix) : _V(adj_matrix.size()), _w(adj_matrix)
{
  for (int i = 0; i < _V; i++)
  {
    if (_w[i].size() != _V)
      throw std::runtime_error("Matrix is not sqaure");
    if (_w[i][i] != 0)
      throw std::runtime_error("Diagonal should be 0's");
    for (int j = i + 1; j < _V; j++)
      if (_w[i][j] != _w[j][i])
        throw std::runtime_error("x-v should equal v-x");
  }
}

/// @brief checks if triangle inequality holds for matrix, important for 1.5x bound.
/// @return 
bool Graph::satisfies_triangle_inequality() const
{
  for (int a = 0; a < _V; a++)
    for (int b = 0; b < _V; b++)
      for (int c = 0; c < _V; c++)
        if (_w[a][c] > _w[a][b] + _w[b][c])
        {
                  std::cout << "Triangle inequality violation:" << std::endl;
          std::cout << "a = " << a << ", b = " << b << ", c = " << c << std::endl;
          std::cout << _w[a][c] << " > "
               << _w[a][b] << " + " << _w[b][c] << std::endl;
          return false;
        }
  return true;
}

Graph::Matrix load_matrix(const std::string &path)
{
  std::ifstream in(path);
  if (!in) throw std::runtime_error("cannot open " + path);

  Graph::Matrix m;
  std::string line;
  while (std::getline(in, line))
  {
    std::istringstream ss(line);
    std::vector<int> row;
    double x;
    while (ss >> x) row.push_back(static_cast<int>(std::lround(x)));
    if (!row.empty()) m.push_back(row);
  }
  return m;
}

int Graph::V() const { return _V; }

int Graph::E() const { return _E; }

int Graph::edge_weight(int v, int w) const
{
  validate_vertex(v);
  validate_vertex(w);
  return _w[v][w];
}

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