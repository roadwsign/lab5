#include <iostream>
#include <thread>
#include <future>
#include <syncstream>
#include <chrono>

using namespace std;

const int quick = 1;
const int slow = 7;

void do_work(const string& name, int sec) {
	this_thread::sleep_for(chrono::seconds(sec));
	osyncstream(cout)<< name << " completed" << endl;
}

void work() {
	auto start = chrono::steady_clock::now();
	future <void> fA3 = async(launch::async, do_work, "A3", slow);
	future <void> fFast = async(launch::async, []() {
		do_work("A2", quick);
		do_work("B2", quick);
		do_work("C2", quick);
		});
	do_work("A1", slow);
	fFast.get();
	do_work("B1", quick);
	fA3.get();
	do_work("C1", quick);

	auto end = chrono::steady_clock::now();
	auto total_sec = chrono::duration_cast<chrono::seconds>(end - start).count();
	cout << "Time: " << total_sec << "s." << endl;
	cout << "Work is done!" << endl;
}

int main() {
	work();
	return 0;
}