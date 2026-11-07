#include <vector>
#include <string>

using namespace std;

struct Edge
{
    int to;
    int weight;
};

struct pV {
    int num;
    int id;
};

class Graph
{
private:
    vector<int> e_was_changed;
    vector<vector<Edge>> adj;
    vector<pV> vertex_list;
    bool directed;

    int get_id(int num);
    int get_V_list_index(int num);
    void change_weight(int first, int second, int new_weight);
    void add_one_edge(int first, int second, int _weight);
    void sort_edges(int ii);
    void sort_vertex();
public:
    Graph();
    Graph(string link);
    ~Graph() = default;

    int size() { return adj.size(); };
    bool is_vertex(int num);
    bool is_edge(int first, int second);
    int weight(int first, int second);
    void add_vertex(int num);
    void add_edge(int first, int second, int _weight);
    void list_of_edges();
    void list_of_edges(int num);
    void list_of_vertex();


    void delete_edge(int first, int second);
    void delete_vertex(int num);
};