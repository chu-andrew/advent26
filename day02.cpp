#include <fstream>
#include <iostream>
#include <ostream>
#include <string>

int main() {
  const std::string FILENAME = "day02.txt";

  std::ifstream f(FILENAME);
  if (!f.is_open()) {
    std::cout << "failed to open " << FILENAME << '\n';
    return 1;
  }

  const std::string COLORS = "roygbv";
  const int K = 6;

  std::string s;
  f >> s;

  int distance = 0;

  for (char c : s) {
    do {
      distance++;
    } while (COLORS[distance % K] != c);
  }

  std::cout << distance << '\n';

  // part 2:
  // optimal arrangement is all Rs, Vs, Bs, Gs, ...
  // distance of (N - 1) full laps plus final stretch

  int lastLap = K;

  // calculate minimum distance from 'r'
  for (int i = 1; i < K; ++i) {
    if (s.find(COLORS[i]) != std::string::npos) {
      lastLap = i;
      break;
    }
  }

  int optimal = s.empty() ? 0 : (s.size() - 1) * K + lastLap;
  std::cout << optimal << '\n';

  return 0;
}
