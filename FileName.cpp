#include<iostream>
#include<fstream>
#include<vector>
#include<list>
#include<chrono>
#include<random>
#include<algorithm>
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

void almostSorted(vector<int>& arr, mt19937& gen) {
	int n = arr.size();
	for (int i = 0; i < n; i++) arr[i] = i;
	if (n < 2) return;
	int k = max(1, n / 100);
	uniform_int_distribution<int> dist(0, n - 1);
	for (int i = 0; i < k; i++) {
		int a = dist(gen);
		int b = dist(gen);
		while (a == b) b = dist(gen);
		swap(arr[a], arr[b]);
	}
}

void generate_random_data(vector<int>& arr, mt19937& gen)
{
	int n = arr.size();
	uniform_int_distribution<int> dist(100000);
	for (int i = 0; i < n; i++)
		arr[i] = dist(gen);
}

//MERGESORT ДЛЯ СПИСКА
void MergeSortList(list<int>& arr) {
	int n = arr.size();
	if (n <= 1) return;
	list<int> left, right;
	auto mid = arr.begin();
	advance(mid, n / 2);
	left.splice(left.begin(), arr, arr.begin(), mid);
	right.splice(right.begin(), arr, mid, arr.end());
	MergeSortList(left);
	MergeSortList(right);
	auto l = left.begin();
	auto r = right.begin();
	while (l != left.end() && r != right.end()) {
		if (*l <= *r) arr.splice(arr.end(), left, l++);
		else arr.splice(arr.end(), right, r++);
	}
	arr.splice(arr.end(), left);
	arr.splice(arr.end(), right);
}

//MERGESORT ДЛЯ ВЕКТОРА
void mergeSort(vector<int>& arr, vector<int>& temp, int left, int right) {
	if (right - left <= 1) return;
	int mid = left + (right - left) / 2;
	mergeSort(arr, temp, left, mid);
	mergeSort(arr, temp, mid, right);
	int i = left;
	int j = mid;
	int k = left;
	while (i < mid && j < right) {
		if (arr[i] <= arr[j]) temp[k++] = arr[i++];
		else temp[k++] = arr[j++];
	}
	while (i < mid) temp[k++] = arr[i++];
	while (j < right) temp[k++] = arr[j++];
	for (int p = left; p < right; p++) arr[p] = temp[p];
}

void MergeSortVec(vector<int>& arr) {
	vector<int> temp(arr.size());
	mergeSort(arr, temp, 0, arr.size());
}

//TIMSORT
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

void mergeRuns(vector<int>& arr, vector<pair<int, int>>& st) {
	int len = st.size();
	int left = st[len - 2].first;
	int mid = st[len - 1].first;
	int right = mid + st[len - 1].second;
	vector<int> temp;
	int i = left;
	int j = mid;
	while (i < mid && j < right) {
		if (arr[i] <= arr[j]) temp.push_back(arr[i++]);
		else temp.push_back(arr[j++]);
	}
	while (i < mid) temp.push_back(arr[i++]);
	while (j < right) temp.push_back(arr[j++]);
	for (int i = 0; i < temp.size(); i++) arr[left + i] = temp[i];
	st[len - 2].second += st[len - 1].second;
	st.pop_back();
}

void timsort(vector<int>& arr) {
	int n = arr.size();
	int minrun = countMinrun(n);
	vector<pair<int, int>> st;
	int i = 0;
	while (i < n) {
		int run = countRun(arr, i);
		if (run < minrun) {
			run = min(minrun, n - i);
			insertionSort(arr, i, i + run - 1);
		}
		st.push_back({ i, run });
		i += run;
		while (st.size() >= 2 &&
			st[st.size() - 2].second <= st.back().second) {
			mergeRuns(arr, st);
		}
	}
	while (st.size() > 1) mergeRuns(arr, st);
}

//ТЕСТ
vector<double> testSort(const vector<int>& data) {
	vector<int> vec1, vec2;
	list<int> lst1, lst2;
	for (int i = 0; i < data.size(); i++) {
		vec1.push_back(data[i]);
		vec2.push_back(data[i]);
		lst1.push_back(data[i]);
		lst2.push_back(data[i]);
	}

	auto start_lst1 = chrono::high_resolution_clock::now();
	MergeSortList(lst1);
	auto end_lst1 = chrono::high_resolution_clock::now();
	double time_lst1 = chrono::duration_cast<chrono::nanoseconds>(end_lst1 - start_lst1).count();

	auto start_vec1 = chrono::high_resolution_clock::now();
	MergeSortVec(vec1);
	auto end_vec1 = chrono::high_resolution_clock::now();
	double time_vec1 = chrono::duration_cast<chrono::nanoseconds>(end_vec1 - start_vec1).count();

	auto start_vec2 = chrono::high_resolution_clock::now();
	timsort(vec2);
	auto end_vec2 = chrono::high_resolution_clock::now();
	double time_vec2 = chrono::duration_cast<chrono::nanoseconds>(end_vec2 - start_vec2).count();

	auto start_lst2 = chrono::high_resolution_clock::now();
	lst2.sort();
	auto end_lst2 = chrono::high_resolution_clock::now();
	double time_lst2 = chrono::duration_cast<chrono::nanoseconds>(end_lst2 - start_lst2).count();
	
	if (!is_sorted(vec1.begin(), vec1.end()) || !is_sorted(vec2.begin(), vec2.end()) || !is_sorted(lst1.begin(), lst1.end()) || !is_sorted(lst2.begin(), lst2.end())) {
		cerr << "Ошибка сортировки!" << endl;
		exit(1);
	}

	return { time_lst1, time_vec1, time_vec2, time_lst2 };
}

void add_to_file(const vector<double>& res, int n, ofstream& file)
{
	file << n << ";";
	for (size_t k = 0; k < res.size(); k++)
		file << int(res[k]) << ";";
	file << "\n";
}

int main() {
	const int TEST_RUNS = 1000;
	vector<int> sizes = { 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000, 50000 };
	random_device rd;
	mt19937 gen(rd());

	ofstream file_sorted("test_sorted.csv");
	file_sorted << "size;mergesort для списка;mergesort для вектора;timsort;встроенный mergesort\n";
	for (int size : sizes)
	{
		double merge_list = 0, merge_vec = 0, tim = 0, list = 0;
		for (int t = 0; t < TEST_RUNS; t++) {
			vector<int> data(size);
			sorted(data);
			vector<double> times = testSort(data);
			merge_list += times[0];
			merge_vec += times[1];
			tim += times[2];
			list += times[3];
		}
		add_to_file({ merge_list / TEST_RUNS, merge_vec / TEST_RUNS, tim / TEST_RUNS, list / TEST_RUNS }, size, file_sorted);
		cout << "size = " << size << " done" << endl;
	}
	file_sorted.close();

	ofstream file_from_end("test_from_end.csv");
	file_from_end << "size;mergesort для списка;mergesort для вектора;timsort;встроенный mergesort\n";
	for (int size : sizes)
	{
		double merge_list = 0, merge_vec = 0, tim = 0, list = 0;
		for (int t = 0; t < TEST_RUNS; t++) {
			vector<int> data(size);
			sorted_from_end(data);
			vector<double> times = testSort(data);
			merge_list += times[0];
			merge_vec += times[1];
			tim += times[2];
			list += times[3];
		}
		add_to_file({ merge_list / TEST_RUNS, merge_vec / TEST_RUNS, tim / TEST_RUNS, list / TEST_RUNS }, size, file_from_end);
		cout << "size = " << size << " done" << endl;
	}
	file_from_end.close();

	ofstream file_almostsorted("test_almostsorted.csv");
	file_almostsorted << "size;mergesort для списка;mergesort для вектора;timsort;встроенный mergesort\n";
	for (int size : sizes)
	{
		double merge_list = 0, merge_vec = 0, tim = 0, list = 0;
		for (int t = 0; t < TEST_RUNS; t++) {
			vector<int> data(size);
			almostSorted(data, gen);
			vector<double> times = testSort(data);
			merge_list += times[0];
			merge_vec += times[1];
			tim += times[2];
			list += times[3];
		}
		add_to_file({ merge_list / TEST_RUNS, merge_vec / TEST_RUNS, tim / TEST_RUNS, list / TEST_RUNS }, size, file_almostsorted);
		cout << "size = " << size << " done" << endl;
	}
	file_almostsorted.close();

	ofstream file_rand("test_rand.csv");
	file_rand << "size;mergesort для списка;mergesort для вектора;timsort;встроенный mergesort\n";
	for (int size : sizes)
	{
		double merge_list = 0, merge_vec = 0, tim = 0, list = 0;
		for (int t = 0; t < TEST_RUNS; t++) {
			vector<int> data(size);
			generate_random_data(data, gen);
			vector<double> times = testSort(data);
			merge_list += times[0];
			merge_vec += times[1];
			tim += times[2];
			list += times[3];
		}
		add_to_file({ merge_list / TEST_RUNS, merge_vec / TEST_RUNS, tim / TEST_RUNS, list / TEST_RUNS }, size, file_rand);
		cout << "size = " << size << " done" << endl;
	}
	file_rand.close();

	return 0;
}