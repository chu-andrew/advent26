#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#include "ortools/linear_solver/linear_solver.h"

using namespace operations_research;

struct Exact {
  double x;
  double y;
};
struct Relative {
  double x;
  double y;
  std::string from;
};
struct Between {
  std::string a;
  std::string b;
};
using Point = std::variant<Exact, Relative, Between>;

struct Constraint {
  std::string name;
  Point point;
};

template <class... Ts> struct overloaded : Ts... {
  using Ts::operator()...;
};

Exact resolve(std::unordered_map<std::string, Point> &points,
              const std::string &name) {
  Point &p = points.at(name);

  Exact result = std::visit(overloaded{
                                [](const Exact &e) -> Exact { return e; },
                                [&](const Relative &r) -> Exact {
                                  Exact from = resolve(points, r.from);
                                  return Exact{from.x + r.x, from.y + r.y};
                                },
                                [&](const Between &between) -> Exact {
                                  Exact a = resolve(points, between.a);
                                  Exact b = resolve(points, between.b);
                                  return {(a.x + b.x) / 2, (a.y + b.y) / 2};
                                },
                            },
                            p);

  p = result;
  return result;
}

Exact resolveQuantum(const std::vector<Constraint> &constraints,
                     const std::string &nname) {

  MPSolver solver("day07_lp", MPSolver::GLOP_LINEAR_PROGRAMMING);
  const double inf = solver.infinity();

  std::unordered_map<std::string, MPVariable *> vx;
  std::unordered_map<std::string, MPVariable *> vy;

  auto buildVars = [&](const std::string &name) {
    if (!vx.contains(name)) {
      vx[name] = solver.MakeNumVar(-inf, inf, name + "_x");
      vy[name] = solver.MakeNumVar(-inf, inf, name + "_y");
    }
  };

  for (const auto &[name, point] : constraints) {
    buildVars(name);

    std::visit(overloaded{
                   [&](const Exact &e) {
                     MPConstraint *cx = solver.MakeRowConstraint(e.x, e.x);
                     cx->SetCoefficient(vx[name], 1.0);
                     MPConstraint *cy = solver.MakeRowConstraint(e.y, e.y);
                     cy->SetCoefficient(vy[name], 1.0);
                   },
                   [&](const Relative &r) {
                     buildVars(r.from);
                     MPConstraint *cx = solver.MakeRowConstraint(r.x, r.x);
                     cx->SetCoefficient(vx[name], 1.0);
                     cx->SetCoefficient(vx[r.from], -1.0);

                     MPConstraint *cy = solver.MakeRowConstraint(r.y, r.y);
                     cy->SetCoefficient(vy[name], 1.0);
                     cy->SetCoefficient(vy[r.from], -1.0);
                   },
                   [&](const Between &b) {
                     buildVars(b.a);
                     buildVars(b.b);
                     MPConstraint *cx = solver.MakeRowConstraint(0.0, 0.0);
                     cx->SetCoefficient(vx[name], 2.0);
                     cx->SetCoefficient(vx[b.a], -1.0);
                     cx->SetCoefficient(vx[b.b], -1.0);

                     MPConstraint *cy = solver.MakeRowConstraint(0.0, 0.0);
                     cy->SetCoefficient(vy[name], 2.0);
                     cy->SetCoefficient(vy[b.a], -1.0);
                     cy->SetCoefficient(vy[b.b], -1.0);
                   },
               },
               point);
  }

  MPObjective *const objective = solver.MutableObjective();
  objective->SetMinimization();

  const MPSolver::ResultStatus status = solver.Solve();
  if (status != MPSolver::OPTIMAL) {
    std::cerr << "Solver did not find an optimal solution (status: "
              << static_cast<int>(status) << ")\n";
    return {};
  }

  return {vx[nname]->solution_value(), vy[nname]->solution_value()};
}

int main() {
  const std::string FILENAME = "day07.txt";

  std::ifstream f(FILENAME);
  if (!f.is_open()) {
    std::cout << "failed to open " << FILENAME << '\n';
    return 1;
  }

  const std::regex reExact(R"(^(\w+) is at (-?\d+),(-?\d+)$)");
  const std::regex reRelative(R"(^(\w+) is ([+-]?\d+),([+-]?\d+) from (\w+)$)");
  const std::regex reBetween(R"(^(\w+) is between (\w+) and (\w+)$)");

  std::unordered_map<std::string, Point> points{};
  std::vector<Constraint> constraints{};
  std::string line;
  std::smatch m;

  while (std::getline(f, line)) {
    if (line.empty()) {
      continue;
    }

    std::string name;
    Point point;
    if (std::regex_match(line, m, reExact)) {
      name = m[1].str();
      point =
          Exact{(double)std::stoi(m[2].str()), (double)std::stoi(m[3].str())};
    } else if (std::regex_match(line, m, reRelative)) {
      name = m[1].str();
      point = Relative{(double)std::stoi(m[2].str()),
                       (double)std::stoi(m[3].str()), m[4].str()};
    } else if (std::regex_match(line, m, reBetween)) {
      name = m[1].str();
      point = Between{m[2].str(), m[3].str()};
    } else {
      continue;
    }
    points[name] = point;
    constraints.emplace_back(name, point);
  }

  Exact shovel = resolve(points, "SHOVEL");
  std::cout << shovel.x << ',' << shovel.y << '\n';

  Exact treasure = resolveQuantum(constraints, "X");
  std::cout << treasure.x << ',' << treasure.y << '\n';

  return 0;
}
