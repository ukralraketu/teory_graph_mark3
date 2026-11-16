#include <sstream>
#include <string>
#include <vector>

class Graph;
struct Edge_F;

enum class UserCommands {
    new_empty_graph
    , read_graph
    , add_vertex
    , add_edge
    , delete_vertex
    , delete_edge
    , list_vertex
    , list_all_edge
    , list_locale_edge  // нет в задании
    , connected_components
    , shortest_path
    , distance_to_all
    , mst

    , exit
    , unknown
};

std::stringstream get_user_input();

UserCommands resolveCommand(const std::string& cmdStr);

std::vector<std::vector<int>> connected_components(const Graph& G);

void show_list_of_edges(const Graph& G);
void show_list_of_vertex(const Graph& G);
void show_list_of_edges(const Graph& G, int num); // нет в задании

void show_connectivity(const Graph& G);

std::vector<std::vector<int>> weak_connected_components(const Graph& G);
std::vector<std::vector<int>> strong_connected_components(const Graph& G);
void show_components(std::vector<std::vector<int>>& components);

struct PathResult
{
    std::vector<int> path;
    long long distance;
};

PathResult shortest_path(const Graph& G, int start, int finish);
std::vector<std::pair<int, long long>> dijkstra_distances(const Graph& G, int start);
void shortest_path_handler(const Graph& G, int start, int finish);
void vertex_to_all_handler(const Graph& G, int start);

std::vector<Edge_F> prim(const Graph& G);
void show_mst(const Graph& G);
