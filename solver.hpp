#include <iostream>
#include <array>
#include <vector>
#include "circuit.hpp"

std::vector<std::vector<int>> makemat(Circuit C){
    int N = C.getsize();
    std::vector<std::vector<int>> mat;
    for (int i = 0; i < N; i++){
        int M = C.adj_list[i].size();
        for(int j = 0; j < N; j++){

            for(int k = 0; k < M; k++){
                int to = C.edges[C.adj_list[i][k]]->to;
                int from = C.edges[C.adj_list[i][k]]->from;
                mat[i][k] =
            }
        }
    }
}


std::vector<int> Gauss(int N, std::vector<std::vector<int>> ar){

}
