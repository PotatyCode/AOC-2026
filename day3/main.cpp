#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
struct Vector {
  int row;
  int column;
  bool operator==(const Vector &other) const {
    return row == other.row && column == other.column;
  }
};
std::vector<std::string> parseFile(const std::string &input);
std::vector<Vector> treePositions();
std::vector<Vector> treeDistances(std::vector<Vector> treePos, int treeId);
std::vector<std::string> code = parseFile("input.txt");
int main() {
  int square_count = 0;
  std::vector<Vector> trees = treePositions();
  std::vector<std::array<Vector, 4>> knownSquares;
  for (int i = 0; i < trees.size(); i++) {
    Vector currentTree = trees[i];
    std::vector<Vector> distances = treeDistances(trees, i);
    for (int j = 0; j < distances.size(); j++) {
      const Vector distance = distances[j];

      const Vector vec1 = {.row = distance.column, .column = -distance.row};
      const Vector vec2 = {.row = distance.column + distance.row,
                           .column = -distance.row + distance.column};
      if (std::find(distances.begin(), distances.end(), vec2) !=
              distances.end() &&
          std::find(distances.begin(), distances.end(), vec1) !=
              distances.end()) {
        square_count++;
        distances.erase(distances.begin() + j);
        j--;
      }
    }
  }
  std::cout << square_count;
}

std::vector<std::string> parseFile(const std::string &input) {
  std::vector<std::string> code;
  std::ifstream file(input);
  std::string line;
  while (std::getline(file, line)) {
    code.push_back(line);
  }
  return code;
}
// Returns a vector of all tree positions
std::vector<Vector> treePositions() {
  std::vector<Vector> finalTreePositions;
  for (int row = 0; row < code.size(); row++) {
    for (int collumn = 0; collumn < code[row].size(); collumn++) {
      if (code[row][collumn] == '#') {
        Vector pos = {.row = row, .column = collumn};
        finalTreePositions.push_back(pos);
      }
    }
  }
  return finalTreePositions;
}
// Returns a vector of all the distances to all other tree's for a given tree
std::vector<Vector> treeDistances(std::vector<Vector> trees, int treeId) {
  std::vector<Vector> distances;
  distances.reserve(trees.size());
  for (int i = treeId + 1; i < trees.size(); i++) {
    Vector distance = {.row = trees[i].row - trees[treeId].row,
                       .column = trees[i].column - trees[treeId].column};
    distances.push_back(distance);
  }
  return distances;
}
