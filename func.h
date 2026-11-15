#include <sstream>
#include <string>
#include <vector>

class Graph;

//struct Edge
//{
//    int to;
//    int weight;
//};
//
//struct Edge_F
//{
//    int from;
//    int to;
//    int weight;
//};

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

    , exit
    , unknown
};

std::stringstream get_user_input();

UserCommands resolveCommand(const std::string& cmdStr);

/*std::vector<std::vector<int>> get_sv_elem()*/;

std::vector<std::vector<int>> connected_components(const Graph& G);

void show_list_of_edges(const Graph& G);
void show_list_of_vertex(const Graph& G);
void show_list_of_edges(const Graph& G, int num); // нет в задании

void show_connectivity(const Graph& G);

std::vector<std::vector<int>> weak_connected_components(const Graph& G);
std::vector<std::vector<int>> strong_connected_components(const Graph& G);
void show_components(std::vector<std::vector<int>>& components);