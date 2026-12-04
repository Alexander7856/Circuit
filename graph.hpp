#pragma once
#include <vector>
#include <queue>
#include <memory>
#include <algorithm>
#include <iostream>
//#include "elements.hpp"


template <typename T>
class Graph{
public:
    std::vector<std::vector<int>> adj_list;
    std::vector<std::shared_ptr<T>> edges;
    int size;

    int getsize(){
        return size;
    }

    Graph(std::vector<std::shared_ptr<T>> els, int size): edges(std::move(els)), size(size){
        adj_list.resize(size);
        int N = edges.size();
        for(int i = 0; i < N; i++){
            int from = edges[i]->from;
            int to = edges[i]->to;
            int edge = edges[i]->number;
            adj_list[from].push_back(edge);
            adj_list[to].push_back(edge);
        }
    }

    std::vector<T> get_all_inc(int u){
        std::vector<T> inc;
        for(int i = 0; i < adj_list[u].size(); i++){
            inc.push_back(edges[adj_list[u][i]]);
        }
        return inc;
    }

    std::vector<int> get_all_nbrs(int u){
        std::vector<int> neighbours;
        for(int i = 0; i < adj_list[u].size(); i++){
            neighbours.push_back(edges[adj_list[u][i]]->to);
            neighbours.push_back(edges[adj_list[u][i]]->from);
        }
        return neighbours;
    }

    std::vector<int> get_to_nbrs(int u){
        std::vector<int> neighbours;
        for(int i = 0; i < adj_list[u].size(); i++){
            int edge_idx = adj_list[u][i];
            if (edges[edge_idx]->from == u) {
                neighbours.push_back(edges[edge_idx]->to);
            }
        }
        return neighbours;
    }

    std::vector<std::vector<int>> oriented_BFS(){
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

            for(int v : get_to_nbrs(last)){

                if (layers_by_node[v] == -1){
                    layers_by_node[v] = layer_last + 1;
                    max_layer = std::max(max_layer, layers_by_node[v]);
                    Q.push(v);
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
