#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
struct Vector {
  int row;
  int collumn;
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
    for (const Vector &distance : distances) {

      Vector point1 = {.row = currentTree.row + distance.collumn,
                       .collumn = currentTree.collumn - distance.row};
      Vector point2 = {.row = currentTree.row + distance.collumn + distance.row,
                       .collumn = currentTree.collumn - distance.row +
                                  distance.collumn};
      if (point1.row > code.size() or point2.row > code.size() or
          point1.collumn > code[i].size() or point2.collumn > code[i].size()) {
        continue;
      }
      if (code[point1.row][point1.collumn] == '#' and
          code[point2.row][point2.collumn] == '#') {
        std::array<Vector, 3> square = {currentTree, point1, point2};
        square_count++;
        continue;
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
        Vector pos = {.row = row, .collumn = collumn};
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
                       .collumn = trees[i].collumn - trees[treeId].collumn};
    distances.push_back(distance);
  }
  return distances;
}
