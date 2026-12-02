#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <ostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
  const std::string FILENAME = "day01.txt";

  std::ifstream f(FILENAME);
  if (!f.is_open()) {
    std::cout << "failed to open " << FILENAME << '\n';
    return 1;
  }

  constexpr int K = 3;

  std::unordered_map<int, int> counter{};

  int x = 0;
  while (f >> x) {
    counter[x]++;
  }

  std::vector<std::pair<int, int>> items(counter.begin(), counter.end());
  std::sort(items.begin(), items.end(),
            [](const auto &a, const auto &b) { return a.second > b.second; });

  std::vector<int> topK{};
  std::vector<int> bottomK{};
  for (int i = 0; i < items.size() && i < K; i++) {
    topK.push_back(items[i].first);
    bottomK.push_back(items[items.size() - 1 - i].first);
  }

  for (int t : topK) {
    std::cout << t << ' ';
  }
  std::cout << '\n';
  std::cout << std::accumulate(topK.begin(), topK.end(), 1,
                               std::multiplies<int>())
            << '\n';

  for (int b : bottomK) {
    std::cout << b << ' ';
  }
  std::cout << '\n';
  std::cout << std::accumulate(bottomK.begin(), bottomK.end(), 1,
                               std::multiplies<int>())
            << '\n';

  return 0;
}
