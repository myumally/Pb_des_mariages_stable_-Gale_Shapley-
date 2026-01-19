#include "pb_mariages_stables.hpp"

int main() {
  const std::vector<std::string>& A = {"A", "B", "C"};
  const std::vector<int> B = {1, 2, 3}; 
  const std::vector<std::vector<int>>& Afav = {{1, 3, 2}, {1, 3, 2}, {3, 1, 2}}; 
  const std::vector<std::vector<std::string>>& Bfav = {{"A", "C", "B"}, {"A", "B", "C"}, {"B", "C", "A"}};
  
  std::vector<std::pair<std::string, int>> couple = Gale_Shapley(A, B, Afav, Bfav);


  for (const auto& c : couple) {
    std::cout << c.first << ": " << c.second << std::endl;
  }

  return 0;
}
