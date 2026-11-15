#include <vector>
#include <string>

using namespace std;

struct Edge
{
    int to;
    int weight;
};

struct Edge_F
{
    int from;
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
    vector<vector<Edge>> adj;
    vector<pV> vertex_list;
    bool directed;

    int get_V_list_index(int num);
    void change_weight(int first, int second, int new_weight);
    void add_one_edge(int first, int second, int _weight);
    void sort_edges(int ii);
    void sort_vertex();
public:
    Graph(bool dir);
    Graph(string link);
    ~Graph() = default;

    int size() const { return adj.size(); };
    bool is_directed() const { return directed; };
    bool is_vertex(int num) const;
    bool is_edge(int first, int second);

    int weight(int first, int second);
    void add_vertex(int num);
    void add_edge(int first, int second, int _weight);

    int get_id(int num) const;
    const vector<pV>& get_vertex_list() const;
    const vector<Edge>& list_of_edge(int num) const;
    vector<Edge_F> list_of_edge() const;


    void delete_edge(int first, int second);
    void delete_vertex(int num);
};

vector<vector<int>> connected_components(const Graph& G);