// ************************************************************************** 
//  File       [cb.cpp]
//  Synopsis   [The main program of 2024 Fall Algorithm PA3: Cycle Breaking]
// **************************************************************************

#include "cb.h"

void CycleBreaking::processing() {
    if(isDirected) {
        graph->MFA_DFS(removedEdges);
    } else {
        graph->Kruskal_mst(removedEdges);
    }
    for (uint32_t i = 0; i < removedEdges.size(); ++i)
        rmWeightSum += removedEdges[i]->weight;
}

Graph::Graph(uint32_t nv, uint32_t ne, bool dir) : Vertices(nv), Edges(ne), directed(dir) {
    if (directed)
        adj = new list<AdjPair>[nv];
    edges.reserve(ne);
}

Graph::~Graph() {
    if (directed)
        delete[] adj;
}

void Graph::addEdge(int &u, int &v, int16_t &w) {
    if (directed)
        adj[u].push_back(make_pair(v, w));

    edges.push_back(Edge{u, v, w});
}

// AI generated begin
void countingSortEdges(std::vector<Edge>& edges) {
    const int min_weight = -100, max_weight = 100;
    const int range = max_weight - min_weight + 1;

    std::vector<int> count(range, 0);
    std::vector<Edge> sorted(edges.size());

    for (const auto& edge : edges) {
        count[edge.weight - min_weight]++;
    }

    for (int i = 1; i < range; ++i) {
        count[i] += count[i - 1];
    }

    for (int i = edges.size() - 1; i >= 0; --i) {
        int index = --count[edges[i].weight - min_weight];
        sorted[index] = edges[i];
    }

    edges = sorted;
}
// AI generated end

void Graph::Kruskal_mst(vector<Edge *> & rmEdges) {
    DisjoinSet set(Vertices);

    countingSortEdges(edges);

    for (int32_t i = edges.size() - 1; i >= 0; --i) {
        if (set.find(edges[i].u) != set.find(edges[i].v))
            set.Union(edges[i].u, edges[i].v);
        else
            rmEdges.push_back(&edges[i]);
    }
}

void Graph::directFindCycle(vector<Edge *> &rmEdges) {
    vector<AdjPair> parents(Vertices);

    for (uint32_t v = 0; v < Vertices; ++v) {
        bool in_Cycle[Vertices] = {false};
        bool addedEdges[Edges] = {false};
        uint8_t color[Vertices] = {0};

        DFS(make_pair(v, 0), -1, color, in_Cycle, parents, rmEdges, addedEdges);
    }
}

// AI generated begin
void Graph::DFS(const AdjPair &ajp, int parent, uint8_t *color, bool *inCycle, vector<AdjPair> &parents, vector<Edge *> &rmEdges, bool *addedEdges) {
    int currentVertex = ajp.first;
    color[currentVertex] = GRAY;

    parents[currentVertex] = make_pair(parent, ajp.second);

    for (auto &neighbor : adj[currentVertex]) {
        int neighborVertex = neighbor.first;

        if (inCycle[neighborVertex]) continue;

        if (color[neighborVertex] == GRAY) {
            directRemoveEdge(neighborVertex, currentVertex, neighbor.second, inCycle, parents, rmEdges, addedEdges);
            parents.clear();
        } else if (color[neighborVertex] == WHITE) {
            DFS(neighbor, currentVertex, color, inCycle, parents, rmEdges, addedEdges);
        }
    }

    color[currentVertex] = BLACK;
}

void Graph::directRemoveEdge(int &start, int &end, int16_t &lastWeight, bool *inCycle, vector<AdjPair> &parents, vector<Edge *> &rmEdges, bool *addedEdges) {
    vector<Edge> cycleEdges;
    Edge currentEdge{end, start, lastWeight};
    Edge minEdge{0, 0, INT16_MAX};

    inCycle[start] = inCycle[end] = true;

    cycleEdges.push_back(currentEdge);
    for (int v = end; v != start; v = parents[v].first) {
        inCycle[v] = true;
        Edge edge{parents[v].first, v, parents[v].second};
        cycleEdges.push_back(edge);
    }

    for (const auto &edge : cycleEdges) {
        if (edge < minEdge) minEdge = edge;
    }

    for (size_t i = 0; i < edges.size(); ++i) {
        if (edges[i] == minEdge && !addedEdges[i]) {
            rmEdges.push_back(&edges[i]);
            addedEdges[i] = true;
            break;
        }
    }
}

void Graph::MFA_DFS(vector<Edge *> &removedEdges) {
    vector<Edge *> tempRemovedEdges;
    Kruskal_mst(tempRemovedEdges);

    for (const auto &edge : tempRemovedEdges) {
        auto it = find(adj[edge->u].begin(), adj[edge->u].end(), make_pair(edge->v, edge->weight));
        if (it != adj[edge->u].end()) {
            adj[edge->u].erase(it);
        }
    }

    for (const auto &edge : tempRemovedEdges) {
        if (edge->weight <= 0) {
            removedEdges.push_back(edge);
            continue;
        }

        adj[edge->u].emplace_back(edge->v, edge->weight);
        if (Cycle_detect()) {
            adj[edge->u].pop_back();
            removedEdges.push_back(edge);
        }
    }
}

bool Graph::Cycle_detect() const {
    vector<uint8_t> color(Vertices, WHITE);

    for (int v = 0; v < static_cast<int>(Vertices); ++v) {
        if (color[v] == WHITE && Cycle_detect_DFS(v, color.data())) {
            return true;
        }
    }
    return false;
}

bool Graph::Cycle_detect_DFS(int &vertex, uint8_t *color) const {
    color[vertex] = GRAY;

    for (const auto &neighbor : adj[vertex]) {
        int neighborVertex = neighbor.first;

        if (color[neighborVertex] == GRAY) {
            return true;
        } else if (color[neighborVertex] == WHITE && Cycle_detect_DFS(neighborVertex, color)) {
            return true;
        }
    }

    color[vertex] = BLACK;
    return false;
}
// AI generated end

DisjoinSet::DisjoinSet(uint32_t &n) : Subset(n) {
    subs = new subset[n];
    makeSet();
}

DisjoinSet::~DisjoinSet() {
    delete[] subs;
}

void DisjoinSet::makeSet() {
    for (uint32_t i = 0; i < Subset; ++i) {
        subs[i].parent = i;
        subs[i].rank = 0;
    }
}

int DisjoinSet::find(int &i) const {
    if (subs[i].parent == i) return i;
    else {
        return find(subs[i].parent);
    }
}

// AI generated begin
void DisjoinSet::Union(int &i, int &j) {
    int Root_i = find(i);
    int Root_j = find(j);
    if (subs[Root_i].rank < subs[Root_j].rank) subs[Root_i].parent = Root_j;
    else if (subs[Root_i].rank > subs[Root_j].rank) {
        subs[Root_j].parent = Root_i;
    } else {
        subs[Root_j].parent = Root_i;
        subs[Root_i].rank++;
    }
}
// AI generated end
