#pragma once
#include <vector>
#include <queue>
#include <memory>
#include <algorithm>
#include <iostream>
#include "elements.hpp"
//changes
class Circuit{
public:
    std::vector<std::vector<int>> adj_list;
    std::vector<std::shared_ptr<Element>> comps;
    int size;

    Circuit(std::vector<std::shared_ptr<Element>> els, int size): comps(els), size(size){
        adj_list.resize(size);
        int N = els.size();
        for(int i = 0; i < N; i++){
            int from = els[i]->from;
            int edge = els[i]->number;
            adj_list[from].push_back(edge);
        }
    }

    int getsize(){
        return size;
    }

    std::vector<std::vector<int>> get_layers_BFS(){
        std::vector<int> layers_by_node(size,-1);
        std::queue<int> Q;

        if (size == 0) return {};

        Q.push(0);
        int max_layer = 0;
        layers_by_node[0] = 0;

        while(!Q.empty()){
            int last = Q.front();
            Q.pop();
            int layer_last = layers_by_node[last];


            for(int i = 0; i < adj_list[last].size(); i++){
                int edge_idx = adj_list[last][i];
                int neighbor = comps[edge_idx]->to;

                if (layers_by_node[neighbor] == -1){
                    layers_by_node[neighbor] = layer_last + 1;
                    max_layer = std::max(max_layer, layers_by_node[neighbor]);
                    Q.push(neighbor);
                }
            }
        }

        std::vector<std::vector<int>> layers(max_layer+1);
        for(int i = 0; i < size; i++){
            int layer = layers_by_node[i];
            if (layer != -1){

                layers[layer].push_back(i);
            }
        }

        return layers;
    }
};
