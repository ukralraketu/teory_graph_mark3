#include <iostream>
#include <Windows.h>
#include <string>
#include <sstream>
#include <queue>
#include <algorithm>

#include "func.h"
#include "graph.h"

using namespace std;

stringstream get_user_input()
{
    string user_input;
    getline(cin, user_input);
    stringstream user_input_ss(user_input);
    return move(user_input_ss);
}

UserCommands resolveCommand(const std::string& cmdStr) {
    if (cmdStr == "new_empty_graph") return UserCommands::new_empty_graph;
    if (cmdStr == "read_graph")      return UserCommands::read_graph;
    if (cmdStr == "add_vertex")      return UserCommands::add_vertex;
    if (cmdStr == "add_edge")        return UserCommands::add_edge;
    if (cmdStr == "delete_vertex")   return UserCommands::delete_vertex;
    if (cmdStr == "delete_edge")     return UserCommands::delete_edge;
    if (cmdStr == "list_vertex")     return UserCommands::list_vertex;
    if (cmdStr == "list_all_edge")   return UserCommands::list_all_edge;
    if (cmdStr == "list_locale_edge") return UserCommands::list_locale_edge;
    if (cmdStr == "connected_components") return UserCommands::connected_components;
    
    if (cmdStr == "exit") return UserCommands::exit;
    return UserCommands::unknown;
}

//std::vector<std::vector<int>> get_sv_elem()
//{
//    vector<vector<int>> vec = {};
//    vector<pair<int, int>>  a;// first - vrtx_num , second - vrtx_status 
//
//}

void reverse_graph(vector<Edge_F>& graph)
{
    int n = graph.size();
    for (int i = 0; i < n; i++)
    {
        int a = graph[i].from;
        graph[i].from = graph[i].to;
        graph[i].to = a;
    }
}



vector<vector<int>> connected_components(const Graph& G)
{
    const int WHITE = 0; // Необработанная
    const int GRAY = 1; // Посещенная
    const int BLACK = 2; // Обработанная

    vector<int> status(G.size(), WHITE);
    vector<vector<int>> components;

    // id -> номер вершины
    vector<int> num_by_id(G.size());

    for (const pV& v : G.get_vertex_list())
    {
        num_by_id[v.id] = v.num;
    }

    // Перебираем все вершины
    for (int start = 0; start < G.size(); start++)
    {
        if (status[start] != WHITE)
            continue;

        vector<int> component;
        queue<int> q;

        // Начинаем новую компоненту
        status[start] = GRAY;
        q.push(start);

        // BFS
        while (!q.empty())
        {
            int current = q.front();
            q.pop();

            // Добавляем вершину в компоненту
            component.push_back(num_by_id[current]);

            // Просматриваем соседей
            for (const Edge& edge : G.list_of_edge(num_by_id[current]))
            {
                int next = G.get_id(edge.to);

                if (status[next] == WHITE)
                {
                    status[next] = GRAY;
                    q.push(next);
                }
            }

            // Все соседи просмотрены
            status[current] = BLACK;
        }

        components.push_back(component);
    }

    return components;
}

void show_list_of_edges(const Graph& G)
{
    cout << "List of edges:" << endl;
    for (const pV& v : G.get_vertex_list())
    {
        show_list_of_edges(G, v.num);
    }
}

void show_list_of_vertex(const Graph& G)
{
    cout << "List of vertex:";
    for (const pV& v : G.get_vertex_list())
    {
        cout << " " << v.num;
    }
    cout << endl;
}

void show_list_of_edges(const Graph& G, int num)    // нет в задании
{
    if (!(G.is_vertex(num)))
    {
        return;
    }
    cout << "Vertex " << num << ":";
    for (const Edge& e : G.list_of_edge(num))
    {
        cout << " " << e.to << ":" << e.weight;
    }
    cout << endl;
}

void show_connectivity(const Graph& G)
{
    if (G.size() == 0)
    {
        cout << "Граф Пустой" << endl;
        return;
    }
    vector<vector<int>> components = connected_components(G);

    for (vector<int>& v : components)
    {
        sort(v.begin(), v.end());
    }

    if (components.size() <= 1)
    {
        cout << "Граф связный" << endl;
    }
    else
    {
        cout << "Граф несвязный" << endl;
    }

    cout << "Количество компонент связности: "
        << components.size() << endl;

    cout << "Компоненты связности:" << endl;

    for (int i = 0; i < components.size(); i++)
    {
        cout << "Компонента " << i + 1 << ":";

        for (int vertex : components[i])
        {
            cout << " " << vertex;
        }

        cout << endl;
    }
}