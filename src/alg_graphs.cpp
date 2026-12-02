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

void Graph::copy_graph(const Graph &g)
{
  V(g.V());
  _E = g.E();

  for (int v = 0; v < _V; v++)
  {
    for (int w : g.adj(v))
    {
      _adj[v].push_back(w);
    }
  }
}

// Constructors
Graph::Graph(int V) : _V(V)
{
  if (_V != 0)
  {
    _adj = new std::list<int>[V];
    _weights = new std::list<int>[V];
  }
}

// copy constructor and operator
Graph::Graph(const Graph &g) : _V(0)
{
  copy_graph(g);
}

Graph &Graph::operator=(const Graph &g)
{
  if (this != &g)
  {
    delete[] _adj;
    _V = 0;
    copy_graph(g);
  }

  return *this;
}

// Move constructor and operator
Graph::Graph(Graph &&g) noexcept : _V(g._V), _E(g._E), _adj(g._adj)
{
  g._V = 0;
  g._E = 0;
  g._adj = nullptr;
}

Graph &Graph::operator=(Graph &&g) noexcept
{
  delete[] _adj;
  _V = g._V;
  _E = g._E = 0;
  _adj = g._adj;

  g._V = 0;
  g._E = 0;
  g._adj = nullptr;

  return *this;
}

// Vertices and edges
int Graph::V() const { return _V; }

void Graph::V(int V)
{
  if (_V != 0 && _V != V)
  {
    throw std::runtime_error("Cannot change the number of vertices of an existing graph");
  }

  _V = V;
  _adj = new std::list<int>[V];
  _weights = new std::list<int>[V];
}

int Graph::E() const { return _E; }

bool Graph::edge(int v, int w) const
{
  validate_vertex(v);
  validate_vertex(w);
  auto &list = _adj[v];
  auto it = std::find(list.begin(), list.end(), w);
  return it != list.end();
}

int Graph::edge_weight(int v, int w) const
{
  validate_vertex(v);
  validate_vertex(w);
  auto &list = _adj[v];
  auto it = std::find(list.begin(), list.end(), w);
  return it != list.end();
}

std::list<int> Graph::adj(int v) const
{
  validate_vertex(v);
  return _adj[v];
}

// bool Graph::is_directed() const { return false; }

int Graph::degree(int v) const
{
  return this->adj(v).size();
}

// Adding/removing edges
void Graph::add_edge(int v, int w, int weight)
{
  validate_vertex(v);
  validate_vertex(w);
  _E++;
  _adj[v].push_back(w);
  _weights[v].push_back(weight);
  _adj[w].push_back(v);
  _weights[w].push_back(weight);
}

void Graph::remove_edge(int v, int w)
{
  validate_vertex(v);
  validate_vertex(w);
  auto &v_list = this->_adj[v];
  auto it = std::find(v_list.begin(), v_list.end(), w);
  v_list.erase(it);

  auto w_list = this->_adj[w];
  it = std::find(w_list.begin(), w_list.end(), v);
  w_list.erase(it);
  this->_E--;
}

// Input/output
std::string Graph::str() const
{
  std::ostringstream sout;
  sout << *this;
  return sout.str();
}

std::ostream &operator<<(std::ostream &out, const Graph &g)
{
  out << g._V << std::endl
      << g._E << std::endl;
  for (int v = 0; v < g._V; v++)
  {
    out << v << ": ";
  auto w_it = g._weights[v].begin();
  for (int w : g._adj[v])
    out << w << "(" << *w_it++ << ") ";
    out << std::endl;
  }

  return out;
}

std::istream &operator>>(std::istream &in, Graph &g)
{
  std::string line;
  while (std::getline(in, line))
  {
    if (g._V == 0)
    {
      g.V(std::stoi(line));
    }
    else
    {
      std::istringstream ss(line);

      int v;
      ss >> v;
      char colon;
      ss >> colon;
      int w;
      while (ss >> w)
      {
          g._E++;
          g._adj[v].push_back(w);
      }
    }
  }

  return in;
}

// Clean up
Graph::~Graph() noexcept
{
  delete[] _adj;
}

/******************************************************************************
 *  Class: DepthFistSearch
 *  A class implementing the depth first search algorithm
 ******************************************************************************/
std::ostream &operator<<(std::ostream &out, Color &c)
{
  switch (c)
  {
  case Color::White:
    return out << "W"; // White
  case Color::Grey:
    return out << "G"; // Grey
  case Color::Black:
    return out << "B"; // Black
  }

  return out << "U"; // Unknown
}

DepthFirstSearch::DepthFirstSearch(Graph &g) : g(g), v_attributes(new VertexAttribute[g.V()])
{
  for (int v = 0; v < g.V(); v++)
  {
    if (v_attributes[v].color == Color::White)
    {
      dfs(v);
    }
  }
}

DepthFirstSearch::DepthFirstSearch(Graph &g, int s) : g(g), v_attributes(new VertexAttribute[g.V()])
{
  if (v_attributes[s].color == Color::White)
  {
    dfs(s);
  }
}

DepthFirstSearch::DepthFirstSearch(Graph &g, std::list<int> &sources) : g(g), v_attributes(new VertexAttribute[g.V()])
{
  for (int s : sources)
  {
    if (v_attributes[s].color == Color::White)
    {
      dfs(s);
    }
  }
}

void DepthFirstSearch::dfs(int u)
{
  time++;

  v_attributes[u].time[0] = time;
  v_attributes[u].color = Color::Grey;
  for (int v : g.adj(u))
  {
    if (v_attributes[v].color == Color::White)
    {
      v_attributes[v].parent = u;
      dfs(v);
    }
  }
  v_attributes[u].color = Color::Black;
  v_attributes[u].component = c_count;
  if (v_attributes[u].parent == -1)
  {
    c_count++;
  }

  time++;
  v_attributes[u].time[1] = time;
}

std::stack<int> DepthFirstSearch::path_to(int v)
{
  std::stack<int> path;
  int x = v;
  while (v_attributes[x].parent != -1)
  {
    path.push(x);
    x = v_attributes[x].parent;
  }
  path.push(x);

  return path;
}

int DepthFirstSearch::component(int v)
{
  return v_attributes[v].component;
}

int DepthFirstSearch::components_count()
{
  return c_count;
}

bool DepthFirstSearch::reachable(int v)
{
  return v_attributes[v].color == Color::Black;
}

const std::list<int> &DepthFirstSearch::in_preorder()
{
  return pre;
}

const std::list<int> &DepthFirstSearch::in_postorder()
{
  return post;
}

std::stack<int> DepthFirstSearch::in_reverse_postorder()
{
  std::stack<int> reverse;
  for (int v : post)
  {
    reverse.push(v);
  }

  return reverse;
}

void DepthFirstSearch::show_in_preorder(std::ostream &out)
{
  for (int v : pre)
  {
    out << v << " ";
  }

  out << std::endl;
}

void DepthFirstSearch::show_in_postorder(std::ostream &out)
{
  for (int v : post)
  {
    out << v << " ";
  }

  out << std::endl;
}

void DepthFirstSearch::show_in_reverse_postorder(std::ostream &out)
{
  std::stack<int> reverse = in_reverse_postorder();
  while (!reverse.empty())
  {
    out << reverse.top() << " ";
    reverse.pop();
  }

  out << std::endl;
}

std::string DepthFirstSearch::str() const
{
  std::ostringstream sout;
  for (int v = 0; v < g.V(); v++)
  {
    sout << v << ": (" << v_attributes[v].time[0]
         << '/' << v_attributes[v].time[1] << ")"
         << " - " << v_attributes[v].color
         << " - " << v_attributes[v].parent
         << " - " << v_attributes[v].component << '\n';
  }

  return sout.str();
}

DepthFirstSearch::~DepthFirstSearch() noexcept
{
  delete[] v_attributes;
}
