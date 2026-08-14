// **************************************************************************
//  File       [sort_tool.cpp]
//  Author     [Yu-Hao Ho]
//  Synopsis   [The implementation of the SortTool Class]
//  Modify     [2020/9/15 Mu-Ting Wu]
//  Modify     [2023/9/12 Ming-Bang Fan]
//  Modify     [2024/9/2 Meng-Chen Wu]
// **************************************************************************

#include "sort_tool.h"
#include<iostream>
#include<climits>
#include<cstdlib>
// Constructor
SortTool::SortTool() {}

void swap(int &a, int &b) {
	int temp = a;
	a = b;
	b = temp;
}

// Insertsion sort method
void SortTool::InsertionSort(vector<int>& data) {
    // Function : Insertion sort
    // TODO : Please complete insertion sort code here
    for (int j = 1; j < data.size(); j++) {
    	int key = data[j];
	int i = j - 1;
	while (i >= 0 && data[i] > key) {
		data[i + 1] = data[i];
		i--;
	}
	data[i + 1] = key;
    }
}

// Quick sort method
void SortTool::QuickSort(vector<int>& data,int f){
    QuickSortSubVector(data, 0, data.size() - 1, f);
}
// Sort subvector (Quick sort)
void SortTool::QuickSortSubVector(vector<int>& data, int low, int high, const int flag) {
    // Function : Quick sort subvector
    // TODO : Please complete QuickSortSubVector code here
    // Hint : recursively call itself
    //        Partition function is needed
    // flag == 0 -> normal QS
    // flag == 1 -> randomized QS
    if (low < high) {
    	int q = (flag == 0) ? Partition(data, low, high) : RandomizedPartition(data, low, high);
	if (q > low) QuickSortSubVector(data, low, q - 1, flag);
	if (q < high) QuickSortSubVector(data, q + 1, high, flag);
    }
}
int SortTool::RandomizedPartition(vector<int>& data, int low, int high){
    // Function : RQS's Partition the vector 
    // TODO : Please complete the function
    int i = low + rand() % (high - low + 1);
    swap(data[i], data[high]);
    return Partition(data, low, high);
}
int SortTool::Partition(vector<int>& data, int low, int high) {
    // Function : Partition the vector 
    // TODO : Please complete the function
    int x = data[high];
    int i = low;
    for (int j = low; j < high; j++) {
    	if (data[j] <= x) {
		swap(data[i], data[j]);
		i++;
	}
    }
    swap(data[i], data[high]);
    return i;
}

// Merge sort method
void SortTool::MergeSort(vector<int>& data){
    MergeSortSubVector(data, 0, data.size() - 1);
}

// Sort subvector (Merge sort)
void SortTool::MergeSortSubVector(vector<int>& data, int low, int high) {
    // Function : Merge sort subvector
    // TODO : Please complete MergeSortSubVector code here
    // Hint : recursively call itself
    //        Merge function is needed
    if (low < high) {
    	int middle = low + (high - low) / 2;
	MergeSortSubVector(data, low, middle);
	MergeSortSubVector(data, middle + 1, high);
	Merge(data, low, middle, middle + 1, high);
    }
}

// Merge
void SortTool::Merge(vector<int>& data, int low, int middle1, int middle2, int high) {
    // Function : Merge two sorted subvector
    // TODO : Please complete the function
    // vecotr<int> left(data.begin() + low, data.begin() + middle2);
    //vector<int> right(data.begin() + middle2, data.begin() + high + 1);
    int n1 = middle1 - low + 1;
    int n2 = high - middle1;
    vector<int> left(n1 + 1);
    vector<int> right(n2 + 1);

    for (int i = 0; i < n1; i++) {
    	left[i] = data[low + i];
    }
    for (int j = 0; j < n2; j++) {
    	right[j] = data[middle2 + j];
    }

    left[n1] = INT_MAX;
    right[n2] = INT_MAX;

    int i = 0, j = 0;
    for (int k = low; k <= high; k++) {
    	if (left[i] <= right[j]) {
		data[k] = left[i];
		i++;
	} else {
		data[k] = right[j];
		j++;
	}
    }
}

// bottom-up style implementation of merge sort
void SortTool::BottomUpMergeSort(vector<int>& data) 
{
  /*TODO :
    Implement merge sort in bottom-up style, in other words,
    without recursive function calls.
    Hint: 
    1. Divide data to n groups of one data each group
    2. Iteratively merge each pair of 2 neighbor groups into one larger group
    3. Finally we obtain exactly one sorted group
  */
    int numGroup = data.size();
    int groupMem = 1;

    while (groupMem < numGroup) {
    	int i = 0;
	while (i + groupMem < numGroup) {
		int low = i;
		int mid = i + groupMem - 1;
		int high = (i + 2 * groupMem - 1 < numGroup - 1) ? i + 2 * groupMem - 1 : numGroup - 1;

		Merge(data, low, mid, mid + 1, high);
		i += 2 * groupMem;
	}
	groupMem *= 2;
    }
}

// Heap sort method, be aware that you are NOT required to implement heap sort in PA1
void SortTool::HeapSort(vector<int>& data) {
    // Build Max-Heap
    BuildMaxHeap(data);
    // 1. Swap data[0] which is max value and data[i] so that the max value will be in correct location
    // 2. Do max-heapify for data[0]
    for (int i = data.size() - 1; i >= 1; i--) {
        swap(data[0],data[i]);
        heapSize--;
        MaxHeapify(data,0);
    }
}

//Max heapify
void SortTool::MaxHeapify(vector<int>& data, int root) {
    // Function : Make tree with given root be a max-heap if both right and left sub-tree are max-heap
}

//Build max heap
void SortTool::BuildMaxHeap(vector<int>& data) {
    heapSize = data.size(); // initialize heap size
    // Function : Make input data become a max-heap
}
