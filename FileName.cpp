#include<iostream>
#include<fstream>
#include<vector>
#include<list>
#include<chrono>
#include<random>
using namespace std;

//ГЕНЕРАТОРЫ
void sorted(vector<int>& arr) {
	int n = arr.size();
	for (int i = 0; i < n; i++) arr[i] = i;
}

void sorted_from_end(vector<int>& arr) {
	int n = arr.size();
	for (int i = 0; i < n; i++) arr[i] = n - i;
}

void almostSorted(vector<int>& arr) {
	int n = arr.size();
	mt19937 gen(42);
	int k = n / 100;
	for (int i = 0; i < n; i++) arr[i] = i;
	uniform_int_distribution<int> dist(0, n - 1);
	for (int i = 0; i < k; i++) {
		int a = dist(gen);
		int b = dist(gen);
		swap(arr[a], arr[b]);
	}
}

void generate_random_data(vector<int>& arr)
{
	int n = arr.size();
	mt19937 gen(42);
	uniform_int_distribution<int> dist(1000000);
	for (int i = 0; i < n; i++)
		arr[i] = dist(gen);
}

//MERGESORT
void MergeSort(list<int>& arr) {
	if (arr.size() <= 1) return;
	list<int> left, right;
	auto mid = arr.begin();
	advance(mid, arr.size() / 2);
	left.splice(left.begin(), arr, arr.begin(), mid);
	right.splice(right.begin(), arr, mid, arr.end());
	MergeSort(left);
	MergeSort(right);
	auto l = left.begin();
	auto r = right.begin();
	while (l != left.end() && r != right.end()) {
		if (*l <= *r) {
			auto cur = l++;
			arr.splice(arr.end(), left, cur);
		}
		else {
			auto cur = r++;
			arr.splice(arr.end(), right, cur);
		}
	}
	arr.splice(arr.end(), left);
	arr.splice(arr.end(), right);
}

//TIMSORT
vector<int> merge(vector<int>& left, vector<int>& right) {
	vector<int> res;
	int l_len = (int)left.size();
	int r_len = (int)right.size();
	int i = 0, j = 0;
	while (i < l_len && j < r_len) {
		if (left[i] <= right[j]) {
			res.push_back(left[i]);
			i++;
		}
		else {
			res.push_back(right[j]);
			j++;
		}
	}
	while (i < l_len) res.push_back(left[i++]);
	while (j < r_len) res.push_back(right[j++]);
	return res;
}

int countRun(vector<int>& arr, int start) {
	int n = arr.size();
	if (start + 1 >= n) return 1;
	bool growth = (arr[start] <= arr[start + 1]);
	int len = 2;
	if (growth)
		while (start + len < n && arr[start + len - 1] <= arr[start + len]) len++;
	else
		while (start + len < n && arr[start + len - 1] > arr[start + len]) len++;
	if (!growth) reverse(arr.begin() + start, arr.begin() + start + len);
	return len;
}

int countMinrun(int n) {
	if (n < 64) return n;
	int flag = 0;
	while (n >= 64) {
		if (n % 2 == 1) flag = 1;
		n = n / 2;
	}
	return n + flag;
}

void insertionSort(vector<int>& arr, int left, int right) {
	int i, j;
	for (i = left + 1; i <= right; i++) {
		int key = arr[i];
		j = i - 1;
		while (j >= left && arr[j] > key) {
			arr[j + 1] = arr[j];
			j--; 
		}
		arr[j + 1] = key;
	}
}

bool mergeCondition(vector<pair<int, int>>& st) {
	int len = st.size();
	if (len < 2) return false;
	return st[len- 1].second >= st[len - 2].second;
}

void mergeRunsInPlace(vector<int>& arr, int st1, int l1, int st2, int l2) {
	vector<int> left(arr.begin() + st1, arr.begin() + st1 + l1);
	vector<int> right(arr.begin() + st2, arr.begin() + st2 + l2);
	vector<int> merged = merge(left, right);
	for (int i = 0; i < merged.size(); i++) arr[st1 + i] = merged[i];
}

void mergeRuns(vector<pair<int, int>>& st, vector<int>& arr) {
	int len = st.size();
	if (len < 2) return;
	int s1 = st[len - 2].first, l1 = st[len - 2].second;
	int s2 = st[len - 1].first, l2 = st[len - 1].second;
	mergeRunsInPlace(arr, s1, l1, s2, l2);
	st[len - 2].second = l1 + l2;
	st.pop_back();
}

vector<int> timsort(vector<int>& arr) {
	int len = arr.size();
	int minrun = countMinrun(len);
	vector<pair<int, int>> runStack;
	int i = 0, run, length;
	while (i < len) {
		run = countRun(arr, i);
		if (run < minrun) {
			length = min(minrun, len - i);
			insertionSort(arr, i, i + length - 1);
			run = length;
		}
		runStack.push_back({ i, run });
		i = i + run;
		while (mergeCondition(runStack)) mergeRuns(runStack, arr);
	}
	while (runStack.size() > 1) mergeRuns(runStack, arr);
	return arr;
}

//ТЕСТ
vector<double> testSort(const vector<int>& data) {
	vector<int> vec;
	list<int> lst1, lst2;
	for (int i = 0; i < data.size(); i++) {
		vec.push_back(data[i]);
		lst1.push_back(data[i]);
		lst2.push_back(data[i]);
	}

	auto start_lst1 = chrono::high_resolution_clock::now();
	MergeSort(lst1);
	auto end_lst1 = chrono::high_resolution_clock::now();
	double time_lst1 = chrono::duration_cast<chrono::microseconds>(end_lst1 - start_lst1).count();

	auto start_vec = chrono::high_resolution_clock::now();
	timsort(vec);
	auto end_vec = chrono::high_resolution_clock::now();
	double time_vec = chrono::duration_cast<chrono::microseconds>(end_vec - start_vec).count();

	auto start_lst2 = chrono::high_resolution_clock::now();
	lst2.sort();
	auto end_lst2 = chrono::high_resolution_clock::now();
	double time_lst2 = chrono::duration_cast<chrono::microseconds>(end_lst2 - start_lst2).count();
	
	return { time_lst1, time_vec, time_lst2 };
}

void add_to_file(const vector<double>& res, int n, ofstream& file)
{
	file << n << ";";
	for (size_t k = 0; k < res.size(); k++)
		file << int(res[k]) << ";";
	file << "\n";
}

int main() {
	const int TEST_RUNS = 10000;
	vector<int> sizes = { 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000, 50000 };

	ofstream file_sorted("test_sorted.csv");
	file_sorted << "size;mergesort;timsort;встроенный mergesort\n";
	for (int size : sizes)
	{
		double merge = 0, tim = 0, list = 0;
		for (int t = 0; t < TEST_RUNS; t++) {
			vector<int> data(size);
			sorted(data);
			vector<double> times = testSort(data);
			merge += times[0];
			tim += times[1];
			list += times[2];
		}
		add_to_file({ merge / TEST_RUNS, tim / TEST_RUNS, list / TEST_RUNS }, size, file_sorted);
		cout << "size = " << size << " done" << endl;
	}
	file_sorted.close();

	ofstream file_from_end("test_from_end.csv");
	file_from_end << "size;mergesort;timsort;встроенный mergesort\n";
	for (int size : sizes)
	{
		double merge = 0, tim = 0, list = 0;
		for (int t = 0; t < TEST_RUNS; t++) {
			vector<int> data(size);
			sorted_from_end(data);
			vector<double> times = testSort(data);
			merge += times[0];
			tim += times[1];
			list += times[2];
		}
		add_to_file({ merge / TEST_RUNS, tim / TEST_RUNS, list / TEST_RUNS }, size, file_from_end);
		cout << "size = " << size << " done" << endl;
	}
	file_from_end.close();

	ofstream file_almostsorted("test_almostsorted.csv");
	file_almostsorted << "size;mergesort;timsort;встроенный mergesort\n";
	for (int size : sizes)
	{
		double merge = 0, tim = 0, list = 0;
		for (int t = 0; t < TEST_RUNS; t++) {
			vector<int> data(size);
			almostSorted(data);
			vector<double> times = testSort(data);
			merge += times[0];
			tim += times[1];
			list += times[2];
		}
		add_to_file({ merge / TEST_RUNS, tim / TEST_RUNS, list / TEST_RUNS }, size, file_almostsorted);
		cout << "size = " << size << " done" << endl;
	}
	file_almostsorted.close();

	ofstream file_rand("test_rand.csv");
	file_rand << "size;mergesort;timsort;встроенный mergesort\n";
	for (int size : sizes)
	{
		double merge = 0, tim = 0, list = 0;
		for (int t = 0; t < TEST_RUNS; t++) {
			vector<int> data(size);
			generate_random_data(data);
			vector<double> times = testSort(data);
			merge += times[0];
			tim += times[1];
			list += times[2];
		}
		add_to_file({ merge / TEST_RUNS, tim / TEST_RUNS, list / TEST_RUNS }, size, file_rand);
		cout << "size = " << size << " done" << endl;
	}
	file_rand.close();

	return 0;
}