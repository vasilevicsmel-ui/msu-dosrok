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

    // Список смежности (более эффективен для разреженных графов)
    std::vector<std::vector<std::pair<int, int>>> graph(n);

    int u, v, w;
    while (in >> u >> v >> w) {
        graph[u].push_back({ v, w });
        graph[v].push_back({ u, w });
    }
    in.close();

    std::vector<int> dist(n, INF);
    std::vector<int> parent(n, -1);
    dist[iv0] = 0;

    // priority_queue хранит пары {расстояние, вершина}
    // greater<> делает её min-heap (минимум на вершине)
    std::priority_queue<std::pair<int, int>,
        std::vector<std::pair<int, int>>,
        std::greater<std::pair<int, int>>> pq;
    pq.push({ 0, iv0 });

    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();

        // Если нашли более короткий путь ранее — пропускаем
        if (d > dist[v]) continue;

        for (auto [to, weight] : graph[v]) {
            if (dist[v] + weight < dist[to]) {
                dist[to] = dist[v] + weight;
                parent[to] = v;
                pq.push({ dist[to], to });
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