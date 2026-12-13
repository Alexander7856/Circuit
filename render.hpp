#pragma once
#include <vector>
#include <cmath>
#include <map>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsItemGroup>
#include <QGraphicsRectItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QGraphicsEllipseItem>
#include <QWheelEvent>
#include <QBrush>
#include <QPointF>
#include <QPen>
#include "eldraw.hpp"
#include "circuit.hpp"
#include "elements.hpp"

std::vector<QPointF> make_grid(QGraphicsScene& scene, std::vector<std::vector<int>>& layers, std::vector<int> layer_of,const Circuit& C){
    std::vector<QPointF> P(C.getsize());
    int M = layers.size();

    auto barycenter = [&](int u, int prev_layer) -> double {
        double sum_y = 0.0;
        int count = 0;
        for (int v : C.get_adj(u)) {
            if (layer_of[v] == prev_layer) {
                sum_y += P[v].y();
                count++;
            }
        }
        return (count > 0) ? (sum_y / count) : 0.0;
    };

    for(int i = 0; i < M; i++){
        if (i > 0){
            std::sort(layers[i].begin(),layers[i].end(), [&](int a, int b){
                return barycenter(a,i-1) < barycenter(b, i-1);
            });
        }
        for (int j = 0; j < layers[i].size(); ++j) {
            int u = layers[i][j];
            double x = i * 300.0;
            double y = j * 300.0;
            P[u] = QPointF(x, y);

            scene.addEllipse(x - 5, y - 5, 10, 10, QPen(Qt::black), QBrush(Qt::black));
            auto* text = scene.addText(QString::number(u));
            text->setPos(x, y - 20);
        }
    }

    return P;
}

QGraphicsLineItem* draw_line(QPointF a, QPointF b){
    QGraphicsLineItem* q = new QGraphicsLineItem(a.x(),a.y(), b.x(),b.y());
    return q;
}

// Рисует для двух точек на одном уровне
QGraphicsItemGroup* draw_branch_help(const Branch &B,
                                     double dx,
                                     double offset_x = 0.0,
                                     double offset_y = 0.0){
    QGraphicsItemGroup* group = new QGraphicsItemGroup();

    int n = B.edge_.size();
    if (n == 0) return group;

    double spacing = 60.0;

    double total_height = (n - 1) * spacing;
    double half_h = total_height / 2.0;

    double length = std::abs(dx);
    double dlength = length/4.0;
    double box_w = 30.0;

    QPointF off_start1(0.0,0.0);
    QPointF off_start2(offset_x,0.0);
    group->addToGroup(draw_line(off_start1,off_start2));

    QPointF l_start(offset_x,0.0);
    QPointF l_end(offset_x, offset_y);
    group->addToGroup(draw_line(l_start,l_end));

    QPointF ll_start(offset_x,offset_y);
    QPointF ll_end(dlength, offset_y);
    group->addToGroup(draw_line(ll_start,ll_end));


    QPointF rr_start(dlength*3,offset_y);
    QPointF rr_end(length-offset_x,offset_y);
    group->addToGroup(draw_line(rr_start,rr_end));

    QPointF l_bus_bot(ll_end.x(),-half_h + offset_y);
    QPointF l_bus_top(ll_end.x(),half_h+offset_y);
    group->addToGroup(draw_line(l_bus_bot,l_bus_top));

    QPointF r_bus_bot(rr_start.x(),-half_h+offset_y);
    QPointF r_bus_top(rr_start.x(),half_h+offset_y);
    group->addToGroup(draw_line(r_bus_bot,r_bus_top));

    for (int i = 0; i < n; i++) {
        double y = n > 1 ? - half_h + i * (total_height/(n-1)) : 0.0;
        y += offset_y;
        QPointF l_start(dlength,y);
        QPointF l_end(length/2.0-box_w,y);
        QPointF r_start(dlength*3.0,y);
        QPointF r_end(length/2.0+box_w,y);

        group->addToGroup(draw_line(l_start,l_end));
        group->addToGroup(draw_line(r_start,r_end));

        QPointF el_pos(length > 0 ? l_end : r_end);
        QGraphicsItemGroup* el = draw(y,B.edge_[i]);
        el->setPos(el_pos);
        el->setZValue(1);
        group->addToGroup(el);

        QGraphicsTextItem* text = new QGraphicsTextItem(QString::fromStdString(B.edge_[i].el_->name_));
        text->setZValue(2);
        text->setPos(el_pos.x() - 13.0,el_pos.y()+13.0);
        QFont font("Arial",12);
        text->setFont(font);
        group->addToGroup(text);

    }

    return group;
}


// Рисует группу параллельно подключенных элементов между двумя узлами start, end
QGraphicsItemGroup* draw_branch(const Branch& B,
                                QPointF start,
                                QPointF end,
                                double offset_x = 0.0,
                                double offset_y = 0.0) {

    //рисует, но не до конца ветку длины dx
    double dx = end.x()- start.x();
    double dy = end.y() - start.y();


    double length = std::abs(dx) < 1e-5 ? std::abs(dy) : std::abs(dx);

    QGraphicsItemGroup* group = draw_branch_help(B,length,offset_x,offset_y);

    double dlength = length/4.0;
    QPointF pos(start.x(),start.y());
    if (std::abs(dx) < 1e-5) {
        group->setRotation(dy > 0 ? 90 : -90);
        QPointF r_1(-offset_y,dy-offset_x);
        QPointF r_2(0.0,dy-offset_x);
        group->addToGroup(draw_line(r_1,r_2));
        QPointF rr_2(0.0,dy);
        group->addToGroup(draw_line(rr_2,r_2));
        group->setPos(pos);

        return group;
    }

    QPointF r_1(length-offset_x,offset_y);
    QPointF r_2(length-offset_x,dy);
    group->addToGroup(draw_line(r_1,r_2));
    QPointF rr_2(length,dy);
    group->addToGroup(draw_line(rr_2,r_2));
    group->setPos(pos);

    return group;
}

class Design_Renderer{
public:
    void render(QGraphicsScene& scene, const Circuit& C){

        auto layers = C.oriented_BFS();

        int N = C.getsize();
        int M = layers.size();

        int layer_0 = 0;
        std::vector<int> layer_of(N,0);
        for(int i = 0; i < M; i++){
            for (int u : layers[i]){
                if (u == 0) layer_0 = i;
                layer_of[u] = i;
            }
        }

        std::vector<std::vector<int>> adj_mat(N, std::vector<int>(N, 0));
        std::vector<QPointF> P = make_grid(scene,layers,layer_of, C);

        for(int j = 0; j < layers[layer_0].size(); j++){

            int u = layers[layer_0][j];
            QPointF from = P[u];
            std::vector<Branch> Br = C.get_inc(u);
            for(int k = 0; k < Br.size(); k++){
                int v = Br[k].adj_;
                QPointF to = P[v];

                if (adj_mat[u][v] == 0 && adj_mat[v][u] == 0){
                    double y_offset = -k*100.0;
                    double x_offset = k*15.0;
                    QGraphicsItemGroup* G = draw_branch(Br[k], from, to, x_offset, y_offset);
                    scene.addItem(G);
                    adj_mat[u][v] = 1;
                    adj_mat[v][u] = 1;
                }
            }
        }

        for(int i = 0; i < M; i++){
            for(int j = 0; j < layers[i].size(); j++){

                int u = layers[i][j];
                QPointF from = P[u];
                std::vector<Branch> Br = C.get_inc(u);
                int count = 0;
                double y_offset = 0;
                for(int k = 0; k < Br.size(); k++){
                    int v = Br[k].adj_;
                    QPointF to = P[v];
                    int spacing = Br[k].edge_.size()*70.0;

                    if (adj_mat[u][v] == 0 && adj_mat[v][u] == 0){
                        double x_offset = count*10.0;
                        QGraphicsItemGroup* G = draw_branch(Br[k], from, to, x_offset, y_offset);
                        scene.addItem(G);
                        adj_mat[u][v] = 1;
                        adj_mat[v][u] = 1;
                        y_offset += spacing;
                    }

                }
            }
        }

    }
};
