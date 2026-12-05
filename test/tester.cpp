#define CATCH_CONFIG_MAIN // Tells Catch2 to provide a main() function
#include <catch2/catch_all.hpp>
#include <fstream>
#include <string>
#include "alg_graphs.h"
#include "alg_tsp.h"

using namespace std;
using Matrix = vector<vector<int>>;

static auto run_christofides(const Graph &g)
{
  if (g.V() == 1)
    return tsp::TspResult{0, {0, 0}}; 

  auto edges = tsp::minimum_spanning_tree(g);
  auto odd = tsp::find_odd_degree_vertices(edges, g.V());
  for (const tsp::Edge &e : tsp::min_weight_matching(g, odd))
    edges.push_back(e);
  return tsp::shortcut(g, tsp::eulerian_circuit(edges, g.V()));
}

static bool valid_tour(const Graph &g, int length, const vector<int> &tour)
{
  if (tour.size() != g.V() + 1 || tour.front() != tour.back())
    return false;
  vector<int> seen(g.V(), 0);
  int sum = 0;
  for (size_t i = 0; i + 1 < tour.size(); i++)
  {
    seen[tour[i]]++;
    sum += g.edge_weight(tour[i], tour[i + 1]);
  }
  return all_of(seen.begin(), seen.end(), [](int c) { return c == 1; }) && sum == length;
}

Matrix tree6 = {
    {0, 4, 7, 12, 10, 12},
    {4, 0, 3, 8, 6, 8},
    {7, 3, 0, 5, 9, 11},
    {12, 8, 5, 0, 14, 16},
    {10, 6, 9, 14, 0, 2},
    {12, 8, 11, 16, 2, 0}};

Matrix example1 = {
    {0, 12, 10, 19, 8},
    {12, 0, 3, 7, 2},
    {10, 3, 0, 6, 20},
    {19, 7, 6, 0, 4},
    {8, 2, 20, 4, 0}};

Matrix example2 = {
    {0, 12, 29, 22, 13, 24},
    {12, 0, 19, 3, 25, 6},
    {29, 19, 0, 21, 23, 28},
    {22, 3, 21, 0, 4, 5},
    {13, 25, 23, 4, 0, 16},
    {24, 6, 28, 5, 16, 0}};

Matrix all_ones = {
    {0, 1, 1, 1},
    {1, 0, 1, 1},
    {1, 1, 0, 1},
    {1, 1, 1, 0}};

Matrix example3 = {
    {0, 3, 4, 2, 7},
    {3, 0, 4, 6, 3},
    {4, 4, 0, 5, 8},
    {2, 6, 5, 0, 6},
    {7, 3, 8, 6, 0}
};

int example3_opt = 19;

TEST_CASE("Check Steps", "[cs]")
{
  Graph g(tree6);

  auto mst = tsp::minimum_spanning_tree(g);
  int mst_weight = 0;
  for (const tsp::Edge &e : mst)
    mst_weight += e.weight;
  CHECK(mst.size() == 5);
  CHECK(mst_weight == 20);

  auto odd = tsp::find_odd_degree_vertices(mst, g.V());
  CHECK(odd == vector<int>{0, 1, 3, 5});

  auto matching = tsp::min_weight_matching(g, odd);
  int matching_weight = 0;
  for (const tsp::Edge &e : matching)
    matching_weight += e.weight;

  CHECK(matching.size() == 2);
  CHECK(matching_weight == 20);

  auto [length, tour] = run_christofides(g);
  CHECK(length == 40);
}

TEST_CASE("Approximation Bound", "[ab]")
{
  Graph g(example3);

  auto [length, tour] = run_christofides(g);

  CHECK(length <= example3_opt * 1.5);
}

TEST_CASE("Tour Validity", "[valid]")
{
  Graph g1(tree6);
  auto [l1, t1] = run_christofides(g1);
  CHECK(valid_tour(g1, l1, t1));

  Graph g2(example1);
  auto [l2, t2] = run_christofides(g2);
  CHECK(valid_tour(g2, l2, t2));

  Graph g3(example2);
  auto [l3, t3] = run_christofides(g3);
  CHECK(valid_tour(g3, l3, t3));
}

TEST_CASE("Edge Cases", "[edge]")
{
  Graph g1(Matrix{{0}});
  auto [l1, t1] = run_christofides(g1);
  CHECK(l1 == 0);

  Graph g2(Matrix{{0, 5}, {5, 0}});
  auto [l2, t2] = run_christofides(g2);
  CHECK(l2 == 10);
  CHECK(t2 == vector<int>{0, 1, 0});

  Graph g3(all_ones);
  auto [l3, t3] = run_christofides(g3);
  CHECK(l3 == 4);
  CHECK(valid_tour(g3, l3, t3));
}

TEST_CASE("Invalid Input", "[invalid]")
{
  CHECK_THROWS(Graph(Matrix{{0, 1}, {1, 0}, {2, 3}}));

  CHECK_THROWS(Graph(Matrix{{1, 2}, {2, 0}}));

  CHECK_THROWS(Graph(Matrix{{0, 1}, {2, 0}}));

  CHECK_NOTHROW(Graph(tree6));
}

