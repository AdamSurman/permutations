#include <cstddef>
#include <iostream>
#include <optional>
#include <vector>

using std::cout;
using std::endl;
using std::string;
using std::optional;
using std::swap;
using std::vector;

class permutator {
	private:
		string data;
		char * dir;
	public:
		permutator(string str) {
			data = str;
			dir = new char[str.length()];
			for (int i = 0; i < str.length(); i++)
				dir[i] = -1;
		}

		~permutator() {
			delete[] dir;
		}

		void print() {
			cout << data << endl;
		}

		optional<size_t> find_lagest_mobile_component() {
			char temp = -1;
			size_t temp_index = 0;
			for (size_t i = 0; i < data.length(); i++) {
				if (i == 0 && dir[i] <= 0) {
					continue;
				}
				if (dir[i] + i >= data.size()) {
					continue;
				}
				if (data[i + dir[i]] >= data[i]) {
					continue;
				}
				if (temp > data[i]) {
					continue;
				}
				temp = data[i];
				temp_index = i;
			}
			if (temp < 0)
				return {};
			return temp_index;
		}

		vector<size_t> find_all_greater(char lmc_val) {
			vector<size_t> ret;
			for (int i = 0; i < data.length(); i++)
				if (data[i] > lmc_val)
					ret.push_back(i);
			return ret;
		}

		optional<string> get_next_perm() {
			auto lmc = find_lagest_mobile_component();
			if (lmc.has_value() == false)
				return {};
			auto lmc_val = data[*lmc];
			swap(data[*lmc], data[*lmc + dir[*lmc]]);
			swap(dir[*lmc], dir[*lmc + dir[*lmc]]);
			auto greater = find_all_greater(lmc_val);
			for (auto i : greater) {
				dir[i] *= -1;
			}
			return data;
		}

		void print_all_permutations() {
			optional<string> next_perm = data;
			while (next_perm.has_value()) {
				print();
				next_perm = get_next_perm();
			}
		}
};

int main() {
	permutator* perm = new permutator("1234");
	perm->print_all_permutations();

	return 0;
}
