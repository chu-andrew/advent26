#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::unordered_set<int>
prune(std::unordered_map<int, std::unordered_set<int>> &g) {
  std::unordered_set<int> perimeter{};
  for (const auto &[k, v] : g) {
    if (v.size() <= 3) {
      perimeter.insert(k);
    }
  }

  for (int p : perimeter) {
    g.erase(p);
  }

  for (auto &[k, v] : g) {
    for (int p : perimeter) {
      v.erase(p);
    }
  }

  return perimeter;
}

std::vector<std::vector<int>>
disentangle(std::unordered_map<int, std::unordered_set<int>> g) {
  int n = g.size();
  int l = std::sqrt(n);
  std::vector<std::vector<int>> grid(l, std::vector<int>(l));

  if (l == 1) {
    grid[0][0] = g.begin()->first;
    return grid;
  }

  auto remove = [&](int u) {
    if (!g.contains(u)) {
      return;
    }
    for (int neighbor : g[u]) {
      g[neighbor].erase(u);
    }
    g.erase(u);
  };

  // find corner
  int start = -1;
  for (const auto &[node, neighbors] : g) {
    if (neighbors.size() == 2) {
      start = node;
      break;
    }
  }

  int next = *g[start].begin();

  for (int layer = 0; layer < l / 2; layer++) {
    int side = l - 2 * layer;
    int ringSize = 4 * (side - 1);

    std::vector<int> ring;
    ring.reserve(ringSize);
    std::unordered_set<int> ringSet;

    ring.push_back(start);
    ringSet.insert(start);
    int curr = next;

    for (int i = 1; i < ringSize; i++) {
      ring.push_back(curr);
      ringSet.insert(curr);

      for (int neighbor : g[curr]) {
        if (!ringSet.contains(neighbor) && g[neighbor].size() <= 3) {
          curr = neighbor;
          break;
        }
      }
    }

    int idx = 0;
    for (int c = layer; c < layer + side - 1; c++) {
      grid[layer][c] = ring[idx++];
    }
    for (int r = layer; r < layer + side - 1; r++) {
      grid[r][layer + side - 1] = ring[idx++];
    }
    for (int c = layer + side - 1; c > layer; c--) {
      grid[layer + side - 1][c] = ring[idx++];
    }
    for (int r = layer + side - 1; r > layer; r--) {
      grid[r][layer] = ring[idx++];
    }

    int innerStart = -1;
    int innerNext = -1;

    if (side > 3) {
      // ring[1] is at (layer, layer + 1)
      for (int neighbor : g[ring[1]]) {
        if (!ringSet.contains(neighbor)) {
          innerStart = neighbor;
          break;
        }
      }
      // ring[2] is at (layer, layer + 2)
      for (int neighbor : g[ring[2]]) {
        if (!ringSet.contains(neighbor)) {
          innerNext = neighbor;
          break;
        }
      }
    }

    for (int u : ring) {
      remove(u);
    }

    start = innerStart;
    next = innerNext;
  }

  // assume graph side length is odd
  grid[l / 2][l / 2] = g.begin()->first;

  return grid;
}

std::pair<int, int> find(const std::vector<std::vector<int>> &grid, int x) {
  for (int i = 0; i < grid.size(); i++) {
    for (int j = 0; j < grid[0].size(); j++) {
      if (grid[i][j] == x) {
        return {i, j};
      }
    }
  }
  return {-1, -1};
}

std::pair<int, int> transform(int r, int c, int orient) {
  if (orient & 1) {
    std::swap(r, c);
  }
  if (orient & 2) {
    r = -r;
  }
  if (orient & 4) {
    c = -c;
  }
  return {r, c};
}

int main() {
  const std::string FILENAME = "day06.txt";

  std::ifstream f(FILENAME);
  if (!f.is_open()) {
    std::cout << "failed to open " << FILENAME << '\n';
    return 1;
  }

  std::unordered_map<int, std::unordered_set<int>> g{};

  std::string line;
  while (std::getline(f, line)) {
    if (line.empty())
      continue;

    std::stringstream ss(line);
    int key;
    char dash;
    ss >> key >> dash;

    int val;
    char comma;
    while (ss >> val) {
      g[key].insert(val);
      g[val].insert(key);

      ss >> comma;
    }
  }

  // part one

  std::unordered_map<int, std::unordered_set<int>> gg = g;
  while (gg.size() > 1) {
    prune(gg);
  }

  // should print (single) center element
  for (const auto &[k, v] : gg) {
    std::cout << k << ' ';
  }
  std::cout << '\n';

  // part two

  std::vector<std::vector<int>> grid = disentangle(g);

  // The light with ID 1 goes at coordinates 47,30.
  // The light with ID 2 goes at coordinates 29,59.
  // The light with ID 3 goes at coordinates 56,35.

  auto [r1, c1] = find(grid, 1);
  auto [r2, c2] = find(grid, 2);
  auto [r3, c3] = find(grid, 3);

  int match = -1;
  int ox = 0, oy = 0;
  for (int orient = 0; orient < 8; orient++) {
    auto [rr1, cc1] = transform(r1, c1, orient);
    auto [rr2, cc2] = transform(r2, c2, orient);
    auto [rr3, cc3] = transform(r3, c3, orient);

    int dx = 47 - rr1;
    int dy = 30 - cc1;

    if ((rr2 + dx == 29 && cc2 + dy == 59) &&
        (rr3 + dx == 56 && cc3 + dy == 35)) {
      match = orient;
      ox = dx;
      oy = dy;
      break;
    }
  }

  if (match == -1) {
    std::cout << "no matching symmetry found\n";
    return 1;
  }

  auto [r2026, c2026] = find(grid, 2026);
  auto [rr2026, cc2026] = transform(r2026, c2026, match);
  std::cout << (rr2026 + ox) << ',' << (cc2026 + oy) << '\n';
  return 0;
}
