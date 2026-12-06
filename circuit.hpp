#pragma once
#include <vector>
#include <queue>
#include <memory>
#include <set>
#include <algorithm>
#include <iostream>
#include "elements.hpp"
#include "reader.hpp"

class Circuit{
public:

    std::vector<std::vector<Branch>> adj_list;
    std::set<int> sources;
    int size;

    int getsize(){
        return size;
    }

    int getsize() const { return size; }

    Circuit(int size, const std::vector<Parsed_Item>& items) : size(size) {
        adj_list.resize(size);
        for (const auto& item : items) {
            add_item(item.from, item.to, item.el);
        }
    }
    //Вспомогательный метод 1
    void add_directed(int u, int v, std::shared_ptr<Element> el, int dir) {
        //либо находим
        for (Branch& B : adj_list[u]) {
            if (B.adj_ == v) {
                B.push_element(std::move(el), dir);
                return;
            }
        }
        //либо создаём
        Branch new_branch(v, {});
        new_branch.push_element(std::move(el), dir);
        adj_list[u].push_back(std::move(new_branch));
    }
    //Вспомогательный метод 2
    void add_item(int from, int to, std::shared_ptr<Element> el) {
        if (el->type_== ElementType::Battery || el->type_== ElementType::Source){
            sources.insert(from);
        }
        add_directed(from, to, el, 1);
        if (from != to) {
            add_directed(to, from, std::move(el), -1);
        }
    }

    std::vector<Branch> get_inc(int u){
        return adj_list[u];
    }

    std::vector<int> get_adj(int u){
        std::vector<int> adj;
        for(int i = 0; i < adj_list[u].size(); i++){
            Branch B = adj_list[u][i];
                adj.push_back(B.adj_);
        }
        return adj;
    }

    std::vector<int> get_out(int u) const {
        std::vector<int> out;
        for (const Branch& B : adj_list[u])
            for (const DElement& d : B.edge_)
                if (d.dir_ == 1) { out.push_back(B.adj_); break; }
        return out;
    }

    std::vector<std::vector<int>> oriented_BFS(int& flag){
        std::vector<int> layers_by_node(size,-1);
        std::queue<int> Q;

        if (size == 0) return {};

        std::set<int> S;
        for(const int& u : sources){
            Q.push(u);
            layers_by_node[u] = 1;
        }

//        Q.push(0);
//        layers_by_node[0] = 1;

        int max_layer = 0;
        while(!Q.empty()){
            int last = Q.front();
            Q.pop();
            int layer_last = layers_by_node[last];

//            for(Branch B: get_inc(last)){
//                int v = B.adj_;
//                for(DElement D: B.edge_){
//                    if (D.el_->type_ == ElementType::Battery && D.dir_ == -1 || D.el_->type_ == ElementType::Source && D.dir_ == -1){
//                        continue;
//                    }
//                    else if (layers_by_node[v] == -1){
//                        layers_by_node[v] = layer_last + 1;
//                        max_layer = std::max(max_layer, layers_by_node[v]);
//                        Q.push(v);
//                    }
//                }
//            }

            for(int v: get_out(last)){
                if (layers_by_node[v] == -1){
                    layers_by_node[v] = layer_last + 1;
                    max_layer = std::max(max_layer, layers_by_node[v]);
                    Q.push(v);
                }
            }

        }
        layers_by_node[0] = 0;

        int total = max_layer + 1;
        std::vector<std::vector<int>> layers(total);
        for(int i = 0; i < size; i++){
            int layer = layers_by_node[i];
            if (layer != -1){
                layers[layer].push_back(i);
            }
            else flag = 0;

        }

        return layers;
    }
};
