#pragma once
#include <iostream>
#include <array>
#include <vector>
#include "circuit.hpp"
#include <cassert>
#include "elements.hpp"

std::vector<std::vector<double>> makemat(Circuit C){//makes a broadened matrix
    int N = C.getsize();
    //N-1 equations for all nodes except ground
    std::vector<std::vector<double>> mat(N-1,std::vector<double>(N,0.0));
    for (int i = 1; i < N; i++){ //for each node except ground
        std::vector<Branch> Br = C.get_inc(i); //all incident branches
        for(Branch b : Br){  //for each branch
            int adj = b.adj_; //neighbour
            for(DElement d: b.edge_){ //for each multiedge,if any

                    mat[i-1][i-1] += d.el_->conductance();
                    if (adj > 0 && adj < N){
                        mat[i-1][adj-1] -= d.el_->conductance();
                        mat[adj-1][i-1] -= d.el_->conductance();
                    }

                mat[i-1][N-1] += d.el_->voltage()*d.dir_*d.el_->conductance();
                mat[i-1][N-1] += d.el_->current_source()*d.dir_;
            }
        }

    }
    return mat;
}

void swap_lines(std::vector<std::vector<double>> &mat, int i, int j){
    for(int k = 0; k < mat[0].size(); k++){
        std::swap(mat[i][k], mat[j][k]);
    }
}

int find_nonzero(std::vector<std::vector<double>> &mat, int i){
    if (abs(mat[i][i]) > 1e-16) return i;
    for(int k = i+1; k < mat.size(); k++){
        if (abs(mat[k][i]) > 1e-16){ return k; }
    }
    return -1;
}

void subtract_line(std::vector<std::vector<double>> &mat, int i, int j, double coef){ // subtract j from i
    for(int k = 0; k < mat[0].size(); k++){
        mat[i][k] -= mat[j][k]*coef;
    }
}


std::vector<double> Gauss(std::vector<std::vector<double>> &mat){
    if (mat.empty() || mat[0].empty()) {
        return {};
    }
    int N = mat.size();
    std::vector<double> X(N, 0);
    for(int i = 0; i < N; i++){
        int k = find_nonzero(mat,i);

        if (k == -1){
            std::cout << "singular matrix!" << '\n';
            return X;
        }

        if (k != i) swap_lines(mat,i,k);

         for(int j = i + 1; j < N; j++){
            double coeft = mat[j][i]/mat[i][i];
            subtract_line(mat, j, i, coeft);
        }

    }
    for(int i = N-1; i >= 0; i--){
        for(int j = i-1; j >= 0; j--){
            double coeft = mat[j][i]/mat[i][i];
            subtract_line(mat, j, i, coeft);
        }
    }
    for(int k = 0; k < N; k++){
        X[k] = mat[k][N]/mat[k][k];
    }
    return X;
}


