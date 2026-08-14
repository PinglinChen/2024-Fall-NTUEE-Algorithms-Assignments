// **************************************************************************
//  File       [main.cpp]
//  Synopsis   [The main program of 2024 fall Algorithm PA2]
// **************************************************************************

#include <iostream>
#include <fstream>
#include "../lib/tm_usage.h"
#include "mps.h"
#include <vector>
#include <utility>

using namespace std;

int main(int argc, char* argv[])
{
    if (argc != 3) {
    	cerr << "Usage: " << argv[0] << " <input file> <output file>" << endl;
	return 1;
    }
    
    CommonNs::TmUsage tmusg;
    CommonNs::TmStat stat;
    
    fstream fin(argv[1]);
    if (!fin) {
    	cerr << "Error opening input file." << endl;
	return 1;
    }

    int num_vertices;
    fin >> num_vertices;

    vector<pair<int, int>> chords;
    int a, b;
    while (fin >> a >> b) {
	if (a > b) std::swap(a, b);
	chords.push_back(make_pair(a, b));
    }
    fin.close();

    tmusg.periodStart();

    int result = maxPlanarSubset(num_vertices / 2, chords);

    tmusg.getPeriodUsage(stat);

    fstream fout(argv[2], ios::out);
    if (!fout) {
    	cerr << "Error opening output file." << endl;
	return 1;
    }

    fout << result << endl;
    for (int i = 0; i < chords.size(); ++i) {
    	if (chords[i].first < chords[i].second) {
		fout << chords[i].first << " " << chords[i].second << endl;
	}
    }   
    fout.close(); 
    
    cout <<"The total CPU time: " << (stat.uTime + stat.sTime) / 1000.0 << "ms" << endl;
    cout <<"memory: " << stat.vmPeak << "KB" << endl;

    return 0;
}
