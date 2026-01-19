#ifndef MARIAGES_STABLES_HPP
#define MARIAGES_STABLES_HPP

#include <vector>
#include <list>
#include <utility>
#include <iostream>
#include <algorithm>


// TA est le type du premier groupe, TB celui du deuxième
// les deux groupes doivent avoir autant de valeur
// les valeurs doivent être unique
// A est le premier groupe
// B est le deuxieme groupe
// Afav contient les membre de B dans l'odre de preference de chaque membre de A 
// Bfav contient les membre de A dans l'odre de preference de chaque membre de B

template<typename TA, typename TB>
std::vector<std::pair<TA, TB>> Gale_Shapley(
    const std::vector<TA>& A, 
    const std::vector<TB>& B, 
    const std::vector<std::vector<TB>>& Afav, 
    const std::vector<std::vector<TA>>& Bfav)
{
    int n = A.size();
    std::list<int> SoloA; // les membres de A solo 

    for(int i = 0; i < n; ++i){
        SoloA.push_back(i); // on passe par les indices par soucis de simplicité
    }

    std::vector<int> Wanted(n, 0); // l'indice correspond aux membres de A, et la valeur à où on en est dans la "liste de souhait" correspondante
    std::vector<int> Couple(n, -1); // l'indice correspond aux membres de B, et la valeur au membre de A correspondant, ou -1 si le membre de B est solo

    while(!SoloA.empty()){
        int a = SoloA.front();

        // on passe encore une fois par les indices
        TB bstr = Afav[a][Wanted[a]];
        auto it = std::find(B.begin(), B.end(), bstr);
        int b = std::distance(B.begin(), it);

        if(Couple[b] == -1){
            Couple[b] = a;
            SoloA.pop_front();
        } else {
            int a0 = Couple[b]; // le membre de A actuellement avec b

            TA astr = A[a];
            TA a0str = A[a0];

            auto ita = std::find(Bfav[b].begin(), Bfav[b].end(), astr);
            int posa = std::distance(Bfav[b].begin(), ita);

            auto ita0 = std::find(Bfav[b].begin(), Bfav[b].end(), a0str);
            int posa0 = std::distance(Bfav[b].begin(), ita0);

            if(posa < posa0){
                Couple[b] = a;
                SoloA.push_back(a0);
                SoloA.pop_front();
            }
        }
        Wanted[a]++;
    }

    std::vector<std::pair<TA, TB>> Results;

    for(int i = 0; i < n; ++i){
        Results.push_back(std::make_pair(A[Couple[i]], B[i])); // on retourne aux vraies valeurs et vrais types
    }

    return Results;
}

#endif
