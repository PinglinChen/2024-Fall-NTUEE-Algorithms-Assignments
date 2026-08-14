// ************************************************************************** 
//  File       [main.cpp]
//  Synopsis   [The main program of 2024 Fall Algorithm PA3: Cycle Breaking]
// **************************************************************************

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "../lib/tm_usage.h"
#include "cb.h"

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <input file> <output file>" << endl;
        return 1;
    }

    CommonNs::TmUsage tmusg;
    CommonNs::TmStat stat;

    tmusg.periodStart();

    fstream fin(argv[1], ios::in);
    if (!fin) {
        cerr << "Error opening input file." << endl;
        return 1;
    }

    char graphType;
    int n, m;
    fin >> graphType >> n >> m;

    Graph graph(n, m, graphType == 'd');

    for (int i = 0; i < m; ++i) {
        int u, v;
        int16_t w;
        fin >> u >> v >> w;
        graph.addEdge(u, v, w);
    }
    fin.close();

    // AI generated begin
    CycleBreaking cycleBreaker;
    cycleBreaker.graph = &graph;
    cycleBreaker.processing();
    // AI generated end
    
    int totalWeight = 0;
    for (const auto& edge : cycleBreaker.removedEdges) {
        totalWeight += edge->weight;
    }

    tmusg.getPeriodUsage(stat);

    fstream fout(argv[2], ios::out);
    if (!fout) {
        cerr << "Error opening output file." << endl;
        return 1;
    }

    fout << totalWeight << endl;
    for (const auto& edge : cycleBreaker.removedEdges) {
        fout << edge->u << " " << edge->v << " " << edge->weight << endl;
    }
    fout.close();

    cout << "The total CPU time: " << (stat.uTime + stat.sTime) / 1000.0 << "ms" << endl;
    cout << "Memory usage: " << stat.vmPeak << "KB" << endl;

    return 0;
}
