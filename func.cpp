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

    if (!G.is_directed())
    {
        vector<vector<int>> components = connected_components(G);
        if (components.size() <= 1)
        {
            cout << "Граф связный" << endl;
        }
        else
        {
            cout << "Граф несвязный" << endl;
        }
        show_components(components);
    }
    else
    {
        vector<vector<int>> weak_components = weak_connected_components(G);
        vector<vector<int>> strong_components = strong_connected_components(G);
        int w = weak_components.size();
        int s = strong_components.size();
        if (w > 1) cout << "Граф несвязный" << endl;
        else if (w == 1 && s > 1) cout << "Граф слабосвязный" << endl;
        else if (w == 1 && s == 1) cout << "Граф сильносвязный" << endl;
        else {
            cout << "Ошибка" << endl;
            return;
        }
        cout << "Компоненты слабой связности:" << endl;
        show_components(weak_components);
        cout << "Компоненты сильной связности:" << endl;
        show_components(strong_components);
    }
}

void show_components(vector<vector<int>>& components)
{
    for (vector<int> vec : components)
    {
        sort(vec.begin(), vec.end());
    }
    cout << "Количество компонент: " << components.size() << endl;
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

vector<vector<int>> weak_connected_components(const Graph& G)
{
    int n = G.size();

    vector<int> num_by_id(n);
    vector<vector<int>> undirected_adj(n);

    // id -> номер вершины
    for (const pV& v : G.get_vertex_list())
        num_by_id[v.id] = v.num;

    // Строим временный неориентированный граф
    for (const Edge_F& e : G.list_of_edge())
    {
        int from = G.get_id(e.from);
        int to = G.get_id(e.to);

        undirected_adj[from].push_back(to);
        undirected_adj[to].push_back(from);
    }

    vector<bool> visited(n, false);
    vector<vector<int>> components;

    // Перебираем все вершины
    for (int start = 0; start < n; start++)
    {
        if (visited[start])
            continue;

        vector<int> component;
        queue<int> q;

        visited[start] = true;
        q.push(start);

        // BFS
        while (!q.empty())
        {
            int current = q.front();
            q.pop();

            component.push_back(num_by_id[current]);

            for (int next : undirected_adj[current])
            {
                if (!visited[next])
                {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }

        components.push_back(component);
    }

    return components;
}

vector<vector<int>> strong_connected_components(const Graph& G)
{
    int n = G.size();

    vector<int> num_by_id(n);
    vector<vector<int>> reverse_adj(n);

    // id -> номер вершины
    for (const pV& v : G.get_vertex_list())
        num_by_id[v.id] = v.num;

    // Строим обратный граф
    for (const Edge_F& e : G.list_of_edge())
    {
        int from = G.get_id(e.from);
        int to = G.get_id(e.to);

        reverse_adj[to].push_back(from);
    }

    vector<bool> visited(n, false);
    vector<int> order;

    // Первый DFS: исходный граф
    auto dfs1 = [&](auto&& self, int v) -> void
        {
            visited[v] = true;

            for (const Edge& e : G.list_of_edge(num_by_id[v]))
            {
                int next = G.get_id(e.to);

                if (!visited[next])
                    self(self, next);
            }

            // Записываем вершину после обхода всех соседей
            order.push_back(v);
        };

    for (int v = 0; v < n; v++)
    {
        if (!visited[v])
            dfs1(dfs1, v);
    }

    // Второй DFS: обратный граф
    fill(visited.begin(), visited.end(), false);

    vector<vector<int>> components;

    auto dfs2 = [&](auto&& self, int v, vector<int>& component) -> void
        {
            visited[v] = true;
            component.push_back(num_by_id[v]);

            for (int next : reverse_adj[v])
            {
                if (!visited[next])
                    self(self, next, component);
            }
        };

    // Обходим вершины в обратном порядке завершения DFS
    for (int i = order.size() - 1; i >= 0; i--)
    {
        int v = order[i];

        if (visited[v])
            continue;

        vector<int> component;
        dfs2(dfs2, v, component);

        components.push_back(component);
    }

    return components;
}