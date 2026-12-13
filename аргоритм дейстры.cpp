#include <iostream>
#include <fstream>
#include <vector>
#include <climits>

const int INF = INT_MAX;

int main() {
    std::ifstream in("/users/staff/staroverov/lectures/images/e.txt");
    if (!in) {
        std::cerr << "Ошибка открытия файла\n";
        return 1;
    }

    int iv0, iv1, n;
    in >> iv0 >> iv1 >> n;

    // Матрица смежности
    std::vector<std::vector<int>> graph(n, std::vector<int>(n, INF));
    for (int i = 0; i < n; i++) graph[i][i] = 0;

    int u, v, w;
    while (in >> u >> v >> w) {
        graph[u][v] = w;
        graph[v][u] = w; // граф неориентированный
    }
    in.close();

    // Алгоритм Дейкстры (классический, O(V²))
    std::vector<int> dist(n, INF);
    std::vector<int> parent(n, -1);
    std::vector<bool> visited(n, false);

    dist[iv0] = 0;

    for (int step = 0; step < n; step++) {
        // Выбираем непосещенную вершину с минимальным расстоянием
        int v = -1;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && (v == -1 || dist[i] < dist[v])) {
                v = i;
            }
        }

        if (v == -1 || dist[v] == INF) break;
        visited[v] = true;

        // Релаксация ребер
        for (int to = 0; to < n; to++) {
            if (graph[v][to] != INF && dist[v] + graph[v][to] < dist[to]) {
                dist[to] = dist[v] + graph[v][to];
                parent[to] = v;
            }
        }
    }

    // Восстановление пути
    std::vector<int> path;
    if (dist[iv1] != INF) {
        for (int v = iv1; v != -1; v = parent[v]) {
            path.push_back(v);
        }
        // Разворачиваем путь (шли от конца к началу)
        std::vector<int> reversed_path(path.rbegin(), path.rend());
        path = reversed_path;
    }

    // Вывод результата
    std::ofstream out("./rez.txt");
    if (path.empty()) {
        out << "Пути не существует\n";
    }
    else {
        out << "Длина пути: " << dist[iv1] << "\n";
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