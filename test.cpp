#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "pb_mariages_stables.hpp"
#include <vector>
#include <string>
#include <algorithm>

// Fonctions de vérification

// Vérifie que le nombre de couples correspond à la taille attendue
// Retourne true si OK, false sinon
template<typename TA, typename TB>
bool verifier_nombre_couples(const std::vector<std::pair<TA, TB>>& couples, size_t taille_attendue) {
  return couples.size() == taille_attendue;
}

// Vérifie que tous les membres de A sont appariés
// Retourne -1 si OK, sinon l'index du premier membre de A manquant
template<typename TA, typename TB>
int verifier_membres_A_apparies(const std::vector<std::pair<TA, TB>>& couples, 
                                 const std::vector<TA>& A) {
  std::vector<TA> membresA_apparies;
  for (const auto& couple : couples) {
    membresA_apparies.push_back(couple.first);
  }
  std::sort(membresA_apparies.begin(), membresA_apparies.end());
  
  for (size_t i = 0; i < A.size(); ++i) {
    if (std::find(membresA_apparies.begin(), membresA_apparies.end(), A[i]) == membresA_apparies.end()) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

// Vérifie que tous les membres de B sont appariés
// Retourne -1 si OK, sinon l'index du premier membre de B manquant
template<typename TA, typename TB>
int verifier_membres_B_apparies(const std::vector<std::pair<TA, TB>>& couples, 
                                 const std::vector<TB>& B) {
  std::vector<TB> membresB_apparies;
  for (const auto& couple : couples) {
    membresB_apparies.push_back(couple.second);
  }
  std::sort(membresB_apparies.begin(), membresB_apparies.end());
  
  for (size_t i = 0; i < B.size(); ++i) {
    if (std::find(membresB_apparies.begin(), membresB_apparies.end(), B[i]) == membresB_apparies.end()) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

// Vérifie l'unicité des appariements (pas de doublons)
// Retourne -1 si OK, sinon l'index du premier doublon trouvé dans A ou B
template<typename TA, typename TB>
int verifier_unicite_appariements(const std::vector<std::pair<TA, TB>>& couples) {
  // Vérifier qu'il n'y a pas de doublons dans les membres de A
  std::vector<TA> membresA;
  for (const auto& couple : couples) {
    membresA.push_back(couple.first);
  }
  std::sort(membresA.begin(), membresA.end());
  auto it = std::unique(membresA.begin(), membresA.end());
  if (it != membresA.end()) {
    // Trouver l'index du doublon dans le vecteur trié
    size_t idx = std::distance(membresA.begin(), it);
    // Trouver l'index original dans couples
    for (size_t i = 0; i < couples.size(); ++i) {
      if (couples[i].first == membresA[idx]) {
        return static_cast<int>(i);
      }
    }
  }

  // Vérifier qu'il n'y a pas de doublons dans les membres de B
  std::vector<TB> membresB;
  for (const auto& couple : couples) {
    membresB.push_back(couple.second);
  }
  std::sort(membresB.begin(), membresB.end());
  auto itB = std::unique(membresB.begin(), membresB.end());
  if (itB != membresB.end()) {
    // Trouver l'index du doublon dans le vecteur trié
    size_t idx = std::distance(membresB.begin(), itB);
    // Trouver l'index original dans couples
    for (size_t i = 0; i < couples.size(); ++i) {
      if (couples[i].second == membresB[idx]) {
        return static_cast<int>(i);
      }
    }
  }
  
  return -1;
}

// Vérifie la stabilité des appariements
// Retourne -1 si stable, sinon l'index du premier couple instable trouvé
template<typename TA, typename TB>
int verifier_stabilite(const std::vector<std::pair<TA, TB>>& couples,
                       const std::vector<TA>& A,
                       const std::vector<TB>& B,
                       const std::vector<std::vector<TB>>& Afav,
                       const std::vector<std::vector<TA>>& Bfav) {
  for (size_t i = 0; i < couples.size(); ++i) {
    TA a = couples[i].first;
    TB b = couples[i].second;
    
    // Trouver l'index de a dans A
    auto it_a = std::find(A.begin(), A.end(), a);
    if (it_a == A.end()) continue;
    size_t idx_a = std::distance(A.begin(), it_a);
    
    // Vérifier pour tous les autres couples
    for (size_t j = 0; j < couples.size(); ++j) {
      if (i == j) continue;
      
      TA a_prime = couples[j].first;
      TB b_prime = couples[j].second;
      
      // Trouver l'index de b_prime dans B
      auto it_b_prime = std::find(B.begin(), B.end(), b_prime);
      if (it_b_prime == B.end()) continue;
      size_t idx_b_prime = std::distance(B.begin(), it_b_prime);
      
      // Vérifier si a préfère b_prime à b
      auto pos_b = std::find(Afav[idx_a].begin(), Afav[idx_a].end(), b);
      auto pos_b_prime = std::find(Afav[idx_a].begin(), Afav[idx_a].end(), b_prime);
      if (pos_b == Afav[idx_a].end() || pos_b_prime == Afav[idx_a].end()) continue;
      
      bool a_prefere_b_prime = (std::distance(Afav[idx_a].begin(), pos_b_prime) < 
                                 std::distance(Afav[idx_a].begin(), pos_b));
      
      // Vérifier si b_prime préfère a à a_prime
      auto pos_a = std::find(Bfav[idx_b_prime].begin(), Bfav[idx_b_prime].end(), a);
      auto pos_a_prime = std::find(Bfav[idx_b_prime].begin(), Bfav[idx_b_prime].end(), a_prime);
      if (pos_a == Bfav[idx_b_prime].end() || pos_a_prime == Bfav[idx_b_prime].end()) continue;
      
      bool b_prime_prefere_a = (std::distance(Bfav[idx_b_prime].begin(), pos_a) < 
                                 std::distance(Bfav[idx_b_prime].begin(), pos_a_prime));
      
      // Si les deux conditions sont vraies, l'appariement n'est pas stable
      if (a_prefere_b_prime && b_prime_prefere_a) {
        return static_cast<int>(i);
      }
    }
  }
  
  return -1;
}

// Vérifie que chaque couple est valide (a appartient à A, b appartient à B)
// Retourne -1 si OK, sinon l'index du premier couple invalide
template<typename TA, typename TB>
int verifier_validite_couples(const std::vector<std::pair<TA, TB>>& couples,
                              const std::vector<TA>& A,
                              const std::vector<TB>& B) {
  for (size_t i = 0; i < couples.size(); ++i) {
    if (std::find(A.begin(), A.end(), couples[i].first) == A.end()) {
      return static_cast<int>(i);
    }
    if (std::find(B.begin(), B.end(), couples[i].second) == B.end()) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

TEST_CASE("Test Gale-Shapley avec l'exemple de main.cpp", "[gale-shapley]") {
  // Données de test identiques à main.cpp
  const std::vector<std::string> A = {"A", "B", "C"};
  const std::vector<int> B = {1, 2, 3}; 
  const std::vector<std::vector<int>> Afav = {{1, 3, 2}, {1, 3, 2}, {3, 1, 2}}; 
  const std::vector<std::vector<std::string>> Bfav = {{"A", "C", "B"}, {"A", "B", "C"}, {"B", "C", "A"}};
  
  // Exécution de l'algorithme
  std::vector<std::pair<std::string, int>> couples = Gale_Shapley(A, B, Afav, Bfav);

  // Vérifications
  SECTION("Vérification du nombre de couples") {
    REQUIRE(verifier_nombre_couples(couples, 3) == true);
  }

  SECTION("Vérification que tous les membres de A sont appariés") {
    int resultat = verifier_membres_A_apparies(couples, A);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification que tous les membres de B sont appariés") {
    int resultat = verifier_membres_B_apparies(couples, B);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de l'unicité des appariements") {
    int resultat = verifier_unicite_appariements(couples);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de la stabilité des appariements") {
    int resultat = verifier_stabilite(couples, A, B, Afav, Bfav);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification des résultats attendus") {
    // Afficher les résultats pour vérification manuelle
    for (const auto& couple : couples) {
      std::cout << couple.first << " est apparié avec " << couple.second << std::endl;
    }
    
    // Vérifier que chaque couple est valide (a appartient à A, b appartient à B)
    int resultat = verifier_validite_couples(couples, A, B);
    REQUIRE(resultat == -1);
  }
}



TEST_CASE("Test Gale-Shapley avec ordre inversé", "[gale-shapley]") {
  // Données de test avec ordre différent
  const std::vector<std::string> A = {"C", "B", "A"};
  const std::vector<int> B = {3, 2, 1}; 
  const std::vector<std::vector<int>> Afav = {{1, 3, 2}, {1, 3, 2}, {3, 1, 2}}; 
  const std::vector<std::vector<std::string>> Bfav = {{"A", "C", "B"}, {"A", "B", "C"}, {"B", "C", "A"}};

  // Exécution de l'algorithme
  std::vector<std::pair<std::string, int>> couples = Gale_Shapley(A, B, Afav, Bfav);

  // Vérifications
  SECTION("Vérification du nombre de couples") {
    REQUIRE(verifier_nombre_couples(couples, 3) == true);
  }

  SECTION("Vérification que tous les membres de A sont appariés") {
    int resultat = verifier_membres_A_apparies(couples, A);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification que tous les membres de B sont appariés") {
    int resultat = verifier_membres_B_apparies(couples, B);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de l'unicité des appariements") {
    int resultat = verifier_unicite_appariements(couples);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de la stabilité des appariements") {
    int resultat = verifier_stabilite(couples, A, B, Afav, Bfav);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de la validité des couples") {
    int resultat = verifier_validite_couples(couples, A, B);
    REQUIRE(resultat == -1);
  }
}

TEST_CASE("Test Gale-Shapley avec ordre différent", "[gale-shapley]") {
  // Données de test avec ordre différent
  const std::vector<std::string> A = {"A", "B", "C"};
  const std::vector<int> B = {1, 2, 3}; 
  const std::vector<std::vector<int>> Afav = {{1, 3, 2}, {1, 3, 2}, {3, 1, 2}}; 
  const std::vector<std::vector<std::string>> Bfav = {{"A", "C", "B"}, {"A", "B", "C"}, {"B", "C", "A"}};

  // Exécution de l'algorithme
  std::vector<std::pair<int, std::string>> couples = Gale_Shapley(B, A, Bfav, Afav);

  SECTION("Vérification du nombre de couples") {
  // Vérifications
    REQUIRE(verifier_nombre_couples(couples, 3) == true);
  }

  SECTION("Vérification que tous les membres de A sont appariés") {
    // Note: couples est (int, string), donc on vérifie couples.second (string) contre A
    int resultat = verifier_membres_B_apparies<int, std::string>(couples, A);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification que tous les membres de B sont appariés") {
    // Note: couples est (int, string), donc on vérifie couples.first (int) contre B
    int resultat = verifier_membres_A_apparies<int, std::string>(couples, B);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de l'unicité des appariements") {
    int resultat = verifier_unicite_appariements<int, std::string>(couples);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de la stabilité des appariements") {
    // Note: couples est (int, string), donc on inverse l'ordre des paramètres
    int resultat = verifier_stabilite<int, std::string>(couples, B, A, Bfav, Afav);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de la validité des couples") {
    // Note: couples est (int, string), donc on inverse l'ordre des paramètres
    int resultat = verifier_validite_couples<int, std::string>(couples, B, A);
    REQUIRE(resultat == -1);
  }
}

TEST_CASE("Test Gale-Shapley avec n=1", "[gale-shapley]") {
  // Données de test avec ordre différent
  const std::vector<std::string> A = {"A"};
  const std::vector<int> B = {1}; 
  const std::vector<std::vector<int>> Afav = {{1}}; 
  const std::vector<std::vector<std::string>> Bfav = {{"A"}};

  // Exécution de l'algorithme
  std::vector<std::pair<std::string, int>> couples = Gale_Shapley(A, B, Afav, Bfav);

  // Vérifications
  SECTION("Vérification du nombre de couples") {
    REQUIRE(verifier_nombre_couples(couples, 1) == true);
  }

  SECTION("Vérification que tous les membres de A sont appariés") {
    int resultat = verifier_membres_A_apparies(couples, A);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification que tous les membres de B sont appariés") {
    int resultat = verifier_membres_B_apparies(couples, B);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de l'unicité des appariements") {
    int resultat = verifier_unicite_appariements(couples);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de la stabilité des appariements") {
    int resultat = verifier_stabilite(couples, A, B, Afav, Bfav);
    REQUIRE(resultat == -1);
  }

  SECTION("Vérification de la validité des couples") {
    int resultat = verifier_validite_couples(couples, A, B);
    REQUIRE(resultat == -1);
  }
}