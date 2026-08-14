// ************************************************************************** 
//  File       [cb.h]
//  Synopsis   [The main program of 2024 Fall Algorithm PA3: Cycle Breaking]
// **************************************************************************

#ifndef CB_H
#define CB_H

#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <list>
using namespace std;

typedef pair<int, int16_t> AdjPair;
typedef pair<int, AdjPair> VPair;
typedef pair<int, int> EdgePair;

#define WHITE 0
#define GRAY  1
#define BLACK 2

struct Edge {
  int u;
  int v;
  int16_t weight;

  // AI generated begin
  bool operator<(const Edge &e) const {
    return weight < e.weight;
  }
  bool operator==(const Edge &e) const {
    return (e.u == u) && (e.v == v) && (e.weight == weight);
  }
  Edge &operator=(const Edge &e) {
    u = e.u;
    v = e.v;
    weight = e.weight;
    return *(this);
  }
  // AI generated end
};

struct subset {
    int parent;
    int rank;
};

class DisjoinSet {
  public :   
    DisjoinSet(uint32_t &);
    ~DisjoinSet();
    void makeSet();
    int find(int &) const;
    void Union(int &, int &);

  private:  
    uint32_t Subset = 0;
    subset *subs;
};

// AI generated begin
class Graph {
  public:
    Graph(uint32_t , uint32_t , bool);
    ~Graph();
    void addEdge(int &, int &, int16_t &);
    void Kruskal_mst(vector<Edge *> &);
    void directFindCycle(vector<Edge *> &);
    void MFA_DFS(vector<Edge *> &);

  private:
    void DFS(const AdjPair &, int, uint8_t *, bool *, vector<AdjPair> &, vector<Edge *> &, bool *);
    void directRemoveEdge(int &, int &, int16_t &, bool *, vector<AdjPair> &, vector<Edge *> &, bool *);
    
    bool Cycle_detect() const;
    bool Cycle_detect_DFS(int &, uint8_t *) const;

    uint32_t Vertices = 0;
    uint32_t Edges = 0;
    bool directed = false;

    list<AdjPair> *adj;
    vector<Edge> edges;
};
// AI generated end

class CycleBreaking {
  public:
    CycleBreaking() {};
    ~CycleBreaking() {};
    void processing();
    bool isDirected = false;
    int rmWeightSum = 0;
    Graph *graph;
    vector<Edge*> removedEdges;
};

#endif // CB_H