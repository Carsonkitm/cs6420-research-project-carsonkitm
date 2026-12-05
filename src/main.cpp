#include <iostream>
#include <fstream>
#include "alg_graphs.h"
#include "alg_stopwatch.h"
#include "alg_tsp.h"

using namespace std;
using namespace tsp;


int main()
{

  vector<int> minimal_tours {19, 2085, 937, 699, 33523};
  vector<string> paths = {"5_d.txt", "17_d.txt", "26_d.txt", "42_d.txt", "48_d.txt"};
  int resource = 0;

  for (string path : paths)
  {
    Graph::Matrix test = load_matrix("../resources/" + path);

    Graph g(test);

    if(!g.satisfies_triangle_inequality())
    {
      cout << "cannot ensure 1.5x bound because triangle inequality does not hold for input" << endl;
    }

    StopWatch s;
    
    
    auto mst = minimum_spanning_tree(g);
    auto odd_vertices = find_odd_degree_vertices(mst, g.V());
    auto min_weight_graph = min_weight_matching(g, odd_vertices);
    for ( Edge e : min_weight_graph)
    {
      mst.push_back(e);
    }
    std::vector<int> circuit = eulerian_circuit(mst, g.V());
    auto [length, tour ] = shortcut(g, circuit);
    cout << "Vertices = " << g.V() << endl;
    cout << "Minimal Tour Weight = " << minimal_tours[resource] << endl;
    cout << "Upper Bound = " << minimal_tours[resource] * 1.5 << endl;
    cout << "##### Christofides #####";
    cout << "\nTime (ns) = " << s.elapsed_time();
    cout << "\nTour Weight = " << length << endl;
    for (int town : tour)
    {
      cout << town << "->";
    }
    cout << endl;

    cout << "\n##### Nearest Neighbor #####";
    s.reset();
    auto [length_nn, tour_nn] = nearest_neighbor(g);
    cout << "\nTime (ns) = " << s.elapsed_time();
    cout << "\nTour Weight = " << length_nn << endl;
    for (int town : tour_nn)
    {
      cout << town << "->";
    }
    cout << endl << endl;

    resource++;
  }

  return 0;
}
