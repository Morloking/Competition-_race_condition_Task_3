#include <iostream>
#include <mutex>
#include <thread>
#include <utility>

class Data {
public:
	int x = 0;
	int y = 0;
	std::mutex mtx;
	Data(int x_val, int y_val) : x(x_val), y(y_val) {}
};
void SwapLock(Data& data_1, Data& data_2) {
	if (&data_1 == &data_2) { return; }
	std::lock(data_1.mtx, data_2.mtx);

	std::swap(data_1.x, data_2.x);
	std::swap(data_1.y, data_2.y);

	data_1.mtx.unlock();
	data_2.mtx.unlock();

}
void SwapScopedLock(Data& data_1, Data& data_2) {
	if (&data_1 == &data_2) { return; }
	std::scoped_lock sc_lock(data_1.mtx, data_2.mtx);

	std::swap(data_1.x, data_2.x);
	std::swap(data_1.y, data_2.y);

}
void SwapUniqueLock(Data& data_1, Data& data_2) {
	if (&data_1 == &data_2) { return; }
	std::unique_lock<std::mutex> un_lock_1(data_1.mtx, std::defer_lock);
	std::unique_lock<std::mutex> un_lock_2(data_2.mtx, std::defer_lock);
	std::lock(un_lock_1, un_lock_2);

	std::swap(data_1.x, data_2.x);
	std::swap(data_1.y, data_2.y);
}
int main() {
	Data d1{ 1,1 };
	Data d2{ 2,2 };
	std::thread t(SwapLock, std::ref(d1), std::ref(d2));
	t.join();
	return 0;
}