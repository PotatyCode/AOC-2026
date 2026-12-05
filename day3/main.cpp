#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
bool isSquare(const std::pair<int, int> &pos, int n);
std::vector<int> allTreesOnRow(int row);
std::vector<std::string> parse_file(const std::string &path);
std::vector<int> distPerTree(int n, const std::vector<int> &treeLocations);
std::vector<int> checkDistances(std::pair<int, int> &pos,
                                const std::vector<int> &distances);
std::vector<std::string> code = parse_file("input.txt");

int main() {
  int squareCount = 0;
  for (int row = 0; row < code.size(); row++) {
    std::vector<int> treeLocations = allTreesOnRow(row);
    for (int j = 0; j < treeLocations.size(); j++) {
      std::pair<int, int> pos = {row, treeLocations[j]};
      std::vector<int> distances = distPerTree(j, treeLocations);
      std::vector<int> workingDistances = checkDistances(pos, distances);
      squareCount += workingDistances.size();
    }
  }
  std::cout << squareCount;
}

std::vector<std::string> parse_file(const std::string &path) {
  std::ifstream file(path);
  std::string line;
  std::vector<std::string> code;

  if (!file)
    return {"failed to parse"};
  while (std::getline(file, line)) {
    code.emplace_back(line);
  }

  std::cout << "parsed file" << std::endl;
  return code;
}
std::vector<int> allTreesOnRow(int row) {
  std::vector<int> treeLocations;
  for (int i = 0; i < code[row].size(); i++) {
    if (code[row][i] == '#') {
      treeLocations.push_back(i);
    }
  }
  return treeLocations;
}
std::vector<int> distPerTree(int n, const std::vector<int> &treeLocations) {
  std::vector<int> distances;
  if (treeLocations.size() == 0) {
    return distances;
  }
  for (int i = n + 1; i < treeLocations.size(); i++) {
    distances.push_back(std::abs(treeLocations[i] - treeLocations[n]));
  }
  return distances;
}
std::vector<int> checkDistances(std::pair<int, int> &pos,
                                const std::vector<int> &distances) {
  std::vector<int> workingDistances;
  for (int i = 0; i < distances.size(); i++) {
    if (isSquare(pos, distances[i])) {
      workingDistances.push_back(distances[i]);
    }
  }
  return workingDistances;
}
bool isSquare(const std::pair<int, int> &pos, int n) {
  if (pos.first + n >= code.size()) {
    return false;
  }
  if (code[pos.first + n][pos.second] == '#' and
      code[pos.first + n][pos.second + n] == '#') {
    return true;
  } else
    return false;
}
