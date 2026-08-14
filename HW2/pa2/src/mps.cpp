// **************************************************************************
//  File       [mps.cpp]
//  Synopsis   [Maximum Planar Subset]
// **************************************************************************

#include "mps.h"
#include <vector>
#include <algorithm>

using namespace std;

// Constructor

void swap(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

int max(int a, int b) {
    return (a >= b) ? a : b;
}

int maxPlanarSubset(int n, vector<pair<int, int>>& chords) {
    int vertices = 2 * n;
    vector<vector<int>> dp(vertices, vector<int>(vertices, 0));
    vector<vector<bool>> chosen(vertices, vector<bool>(vertices, false));
    vector<int> chord_ends(vertices, -1);

    for (const auto& chord : chords) {
        int a = chord.first;
        int b = chord.second;
        if (a > b) swap(a, b);
        chord_ends[b] = a;
    }

    for (int l = 1; l < vertices; ++l) {
        for (int i = 0; i < vertices - l; ++i) {
            int j = i + l;
            dp[i][j] = dp[i][j - 1];

            if (chord_ends[j] == i) {
                dp[i][j] = max(dp[i][j], dp[i + 1][j - 1] + 1);
                chosen[i][j] = true;
            }

            int k = chord_ends[j];
            if (k != -1 && k >= i) {
                dp[i][j] = max(dp[i][j], dp[i][k - 1] + 1 + dp[k + 1][j - 1]);
                if (dp[i][j] == dp[i][k - 1] + 1 + dp[k + 1][j - 1]) {
                    chosen[k][j] = true;
                }
            }
        }
    }

    vector<pair<int, int>> mps_chords;
    function<void(int, int)> backtrack = [&](int i, int j) {
    	if (i >= j) return;

    	int k = chord_ends[j];
    
    	if (chosen[i][j] && chord_ends[j] == i) {
       		mps_chords.emplace_back(i, j);
        	backtrack(i + 1, j - 1);
    	}
    	else if (k != -1 && k >= i && dp[i][j] == dp[i][k - 1] + 1 + dp[k + 1][j - 1]) {
        	mps_chords.emplace_back(k, j);
        	backtrack(i, k - 1);
        	backtrack(k + 1, j - 1);
    	} 
    	else {
        	backtrack(i, j - 1);
    	}
    };


    backtrack(0, vertices - 1);

    std::sort(mps_chords.begin(), mps_chords.end());

    chords = mps_chords;

    return dp[0][vertices - 1];
}
