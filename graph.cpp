#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "graph.h"

using namespace std;


Graph::Graph(bool dir)
    : directed(dir) {}

Graph::Graph(string link)
{
    ifstream file(link);
    if (!file.is_open())
    {
        cout << "Error: file not opened (" << link << ")" << std::endl;
        throw std::runtime_error("Failed to open graph file");
    }

    int x;
    char type;
    file >> x >> type;
    if (type == 'D')
    {
        directed = true;
    }
    else if (type == 'U')
    {
        directed = false;
    }
    else
    {
        cout << "uncorrect graph type" << endl;
    }

    adj.resize(x);
    vertex_list.resize(x);
    for (int i = 0; i < x; i++)
    {
        vertex_list[i].num = i + 1;
        vertex_list[i].id = i;
    }
    string line;
    getline(file, line);
    for (int i = 0; i < x; i++)
    {
        getline(file, line);
        stringstream subline(line);
        string edge;
        while (subline >> edge)
        {
            int del = edge.find(':');
            int to = stoi(edge.substr(0,del));
            int weight = stoi(edge.substr(del+1));
            Edge _Edge {to, weight};
            adj[i].push_back(_Edge);
        }
        cout << i << endl;
        // sort_edges(i + 1);
    }
    file.close();
    for (int i = 0; i < x; i++)
    {
        sort_edges(vertex_list[i].num); 
    }
}

bool Graph::is_vertex(int num) const
{
    auto v = find_if(vertex_list.begin(), vertex_list.end(), [num](const pV& vertex) {
        return vertex.num == num;
    });

    if (v == vertex_list.end())
    {
        cout << "vertex \"" << num << "\" undefined" << endl;
        return false;
    }
    return true;
}

bool Graph::is_edge(int first, int second)
{
    if (!is_vertex(first))
    {
        return false;
    }
    int first_vec_id = get_id(first);

    int n = adj[first_vec_id].size();
    for (int i = 0; i < n; i++)
    {
        if (adj[first_vec_id][i].to == second)
        {
            return true;
        }
    }
    return false;
}

int Graph::weight(int first, int second)
{
    if (!is_edge(first, second))
    {
        cout << "an edge from \"" << first << "\" to \"" << second << "\" isn't exist" << endl;
        return 0;
    }
    int first_vec_id = get_id(first);
    
    int n = adj[first_vec_id].size();
    for (int i = 0; i < n; i++)
    {
        if (adj[first_vec_id][i].to == second)
        {
            return adj[first_vec_id][i].weight;
        }
    }
    return 0;
}

void Graph::add_vertex(int num)
{
    if (is_vertex(num))
    {
        cout << "a vertex \"" << num << "\" already exist" << endl;
        return;
    }
    adj.emplace_back();
    vertex_list.push_back({num, size() - 1});
    if (size() != 1 && num < vertex_list[size() - 2].num)
    {
        sort_vertex();
    }
}

void Graph::add_edge(int first, int second, int _weight)
{
    if (!(is_vertex(first) && is_vertex(second)))
    {
        return;
    }

    if (_weight <= 0)
    {
        cout << "a weight \"" << _weight << "\" must be positive integer number" << endl;
        return;
    }

    bool exist = false;
    if (is_edge(first, second))
    {
        if (weight(first, second) == _weight)
        {
            cout << "That Edge already exist" << endl;
            return;
        }
        else
        {
            exist = true;
        }
    }
    if (exist)
    {
        change_weight(first, second, _weight);
        if (!directed) change_weight(second, first, _weight);
    }
    else
    {
        add_one_edge(first, second, _weight);
        if (!directed) add_one_edge(second, first, _weight);
    }
}

void Graph::change_weight(int first, int second, int new_weight)
{
    int first_vec_id = get_id(first);
    int n = adj[first_vec_id].size();
    for (int i = 0; i < n; i++)
    {
        if (adj[first_vec_id][i].to == second)
        {
            int old_weight = adj[first_vec_id][i].weight;
            adj[first_vec_id][i].weight = new_weight;
            cout << "Edge " << first << " -> " << second << " : ";
            cout << "The weight was changed " << old_weight << " -> " << adj[first_vec_id][i].weight << endl;
        }
    }
}

void Graph::add_one_edge(int first, int second, int _weight)
{
    Edge e {second , _weight};
    int first_vec_id = get_id(first);
    adj[first_vec_id].push_back(e);
    cout << "Edge " << first << " -> " << second << " : ";
    cout << "Was created. Weight=" << _weight << endl;
    if (adj[first_vec_id].size() != 1 && e.to < adj[first_vec_id][adj[first_vec_id].size() - 2].to)
    {
        sort_edges(first);
    }
}


void Graph::delete_vertex(int num)
{
    if (!is_vertex(num)) return;

    int v_id = get_id(num);
    int vl_id = get_V_list_index(num);
    int n = adj[v_id].size();
    for (int i = 0; i < n; i++)
    {
        delete_edge(adj[v_id][i].to , num);
    }

    // пробег по всем рёбрам
    if (directed)
    {
        int adj_size = size();
        for (int i = 0; i < adj_size; i++)
        {
            auto it = std::lower_bound(adj[i].begin(), adj[i].end(), num, 
            [](const Edge& edge, int target) {
                return edge.to < target;
            });

            if (it != adj[i].end() && it->to == num) 
            {
                delete_edge(vertex_list[i].num, num);
            }
        } 
    }
    vertex_list.erase(vertex_list.begin() + vl_id);
    adj.erase(adj.begin() + v_id);
    int m = vertex_list.size();
    for (int i = 0; i < m; i++)
    {
        if (vertex_list[i].id > v_id)
        {
            vertex_list[i].id -= 1;
        }
    }

}
// когда удаляем вершину, надо подчистить связанные с ней ребра у других вершин
// upd 1 : когда граф неориентированный то нормально, цикл в delete_vertex убирает рёбра. Осталось решить это в случае с ориентированным графом
// upd 2 : вроде сделал перебором, подругому впадлу думать
// upd 3 : переделка в бинарный поиск

void Graph::delete_edge(int first, int second)
{
    if (!is_edge(first, second))
    {
        cout << "There is no edge" << endl;
        return;
    }
    int first_adj_id = get_id(first);
    int n = adj[first_adj_id].size();
    for (int i = 0; i < n; i++)
    {
        if (adj[first_adj_id][i].to == second)
        {
            adj[first_adj_id].erase(adj[first_adj_id].begin() + i);
            cout << "Edge " << first << " -> " << second << " : ";
            cout << "Was deleted." << endl;
            break;
        }
    }
    if (!directed)
    {
        int second_adj_id = get_id(second);
        int m = adj[second_adj_id].size();
        for (int j = 0; j < m; j++)
        {
            if (adj[second_adj_id][j].to == first)
            {
                adj[second_adj_id].erase(adj[second_adj_id].begin() + j);
                cout << "Edge " << second << " -> " << first << " : ";
                cout << "Was deleted." << endl;
                break;
            }
        }
    }
}

int Graph::get_id(int num) const
{
    if (!is_vertex(num)) return -1;

    auto num_v = find_if(vertex_list.begin(), vertex_list.end(), [num](const pV& vertex) {
        return vertex.num == num;
    });

    return num_v->id;
}

void Graph::sort_vertex()
{
    sort(vertex_list.begin(), vertex_list.end(), [](const pV& a, const pV& b) {
        return a.num < b.num;
    });
}

void Graph::sort_edges(int num)
{
    int num_vec_id = get_id(num);
    sort(adj[num_vec_id].begin(), adj[num_vec_id].end(),
        [](const Edge& a, const Edge& b)
        {
            return a.to < b.to;
        });
}

int Graph::get_V_list_index(int num)
{
    if (!is_vertex(num)) return -1;

    auto it = find_if(vertex_list.begin(), vertex_list.end(),
        [num](const pV& vertex) {
            return vertex.num == num;
        });

    return distance(vertex_list.begin(), it);
}

const vector<Edge>& Graph::list_of_edge(int num) const
{
    static const std::vector<Edge> empty_vec;
    if (!is_vertex(num)) return empty_vec;
    int v_id = get_id(num);
    return (adj[v_id]); 
}

vector<Edge_F> Graph::list_of_edge() const
{
    vector<Edge_F> vec {};
    int n = size();
    for (int i = 0; i < n; i++)
    {
        int from = vertex_list[i].num;
        int v_id = vertex_list[i].id;
        int m = adj[v_id].size();
        for (int j = 0; j < m; j++)
        {
            Edge_F e = {from, adj[v_id][j].to , adj[v_id][j].weight };
            vec.push_back(e);
        }
    }
    return vec;
}

const vector<pV>& Graph::get_vertex_list() const
{
    return vertex_list;
}