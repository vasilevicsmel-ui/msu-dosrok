#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <climits>

const int INF = INT_MAX;

int main() {
    std::ifstream in("/users/staff/staroverov/lectures/images/e.txt");
    if (!in) return 1;

    int iv0, iv1, n;
    in >> iv0 >> iv1 >> n;

    // В задаче 18 ребра заданы БЕЗ весов
    std::vector<std::vector<int>> graph(n);

    int u, v;
    while (in >> u >> v) {
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    in.close();

    // BFS (алгоритм волны)
    std::vector<int> dist(n, INF);
    std::vector<int> parent(n, -1);
    std::queue<int> q;

    dist[iv0] = 0;
    q.push(iv0);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int to : graph[v]) {
            if (dist[to] == INF) {
                dist[to] = dist[v] + 1;
                parent[to] = v;
                q.push(to);
            }
        }
    }

    // Восстановление пути
    std::vector<int> path;
    if (dist[iv1] != INF) {
        for (int v = iv1; v != -1; v = parent[v]) {
            path.push_back(v);
        }
        std::vector<int> rev(path.rbegin(), path.rend());
        path = rev;
    }

    std::ofstream out("./rez.txt");
    if (path.empty()) {
        out << "Пути не существует\n";
    }
    else {
        out << "Длина пути (в ребрах): " << dist[iv1] << "\n";
        out << "Путь: ";
        for (size_t i = 0; i < path.size(); i++) {
            if (i > 0) out << " -> ";
            out << path[i];
        }
        out << "\n";
    }
    out.close();

    return 0;
}