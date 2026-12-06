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



// Создаёт сетку из узлов
std::vector<QPointF> make_grid(QGraphicsScene& scene, Circuit C){
    auto layers = C.unoriented_BFS();
    std::vector<QPointF> P(C.getsize());
    int M = layers.size();


    std::vector<int> layer_of(C.size);
    for(int i = 0; i < layers.size(); i++){
        for (int u : layers[i]){
            layer_of[u] = i;
        }
    }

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
            double y = j * 200.0;
            P[u] = QPointF(x, y);

            scene.addEllipse(x - 5, y - 5, 10, 10, QPen(Qt::black), QBrush(Qt::black));
            auto* text = scene.addText(QString::number(u));
            text->setPos(x, y - 20);
        }
    }

    return P;
}

// Рисует группу параллельно подключенных элементов между двумя узлами start, end
QGraphicsItemGroup* draw_branch(Branch B,
                                QPointF start,
                                QPointF end,
                                double offset_x = 0.0,
                                double offset_y = 0.0) {
    QGraphicsItemGroup* group = new QGraphicsItemGroup();

    int n = B.edge_.size();
    if (n == 0) return group;

    // Параметры отрисовки, элемент вложен в рамку
    double spacing = 60.0;
    double box_w = 60.0;
    double box_h = 30.0;
    QPen wirePen(Qt::black, 1);

    double total_height = (n - 1) * spacing;
    double half_h = total_height / 2.0;

    // Вычисляем длину вектора между start и end
    double dx = end.x() - start.x();
    double dy = end.y() - start.y();
    double length = std::sqrt(dx*dx + dy*dy);

    // Левая ветка
    QGraphicsLineItem* left_wire = new QGraphicsLineItem(0, 0, length/8.0 + offset_x, offset_y);
    QGraphicsLineItem* left_branch = new QGraphicsLineItem(length/8.0 + offset_x, offset_y - half_h, length/8.0 + offset_x, offset_y + half_h);

    left_wire->setPen(wirePen);
    left_branch->setPen(wirePen);
    group->addToGroup(left_wire);
    group->addToGroup(left_branch);

    // Правая ветка
    QGraphicsLineItem* right_wire = new QGraphicsLineItem(length, 0, length - length/8.0 + offset_x, offset_y);
    QGraphicsLineItem* right_branch = new QGraphicsLineItem(length - length/8.0 + offset_x, offset_y - half_h, length - length/8.0 + offset_x, offset_y + half_h);
    right_wire->setPen(wirePen);
    right_branch->setPen(wirePen);
    group->addToGroup(right_wire);
    group->addToGroup(right_branch);

    // Ветки с элементами
    for (int i = 0; i < n; i++) {

            // Все элементы и провода смещаются на offset
            double y = offset_y - half_h + i * spacing;

            QGraphicsLineItem* wire1 = new QGraphicsLineItem(length/8.0 + offset_x, y, length/2.0 - box_w/2.0, y);
            QGraphicsLineItem* wire2 = new QGraphicsLineItem(length/2.0  + box_w/2.0, y, length - length/8.0 + offset_x, y);
            wire1->setPen(wirePen);
            wire2->setPen(wirePen);
            group->addToGroup(wire1);
            group->addToGroup(wire2);

            // Элемент, внешний вид определяется типом
            QGraphicsItemGroup* el = draw(y,B.edge_[i]);
            el->setPos(length/2.0-box_w/2.0,0);
            group->addToGroup(el);

            // Подпись
            QGraphicsTextItem* text = new QGraphicsTextItem(QString::fromStdString(B.edge_[i].el_->name_));
            text->setPos(length/2.0+5, y-box_h/2.0);
            text->setFlag(QGraphicsItem::ItemIgnoresTransformations, true); // Чтобы не поворачивалась вместе с картинкой
            group->addToGroup(text);

    }

    // Теперь поворачиваем на нужный угол
    group->setPos(start);

    double angle = std::atan2(dy, dx) * 180.0 / M_PI;
    group->setRotation(angle);

    return group;
}

// Рисует все исходящие из узла рёбра
void draw_adj(QGraphicsScene& scene, Circuit C, int u, std::vector<QPointF> P, std::vector<std::vector<int>>& adj_mat) {
    std::vector<Branch> Br = C.get_inc(u);
    QPointF from = P[u];

    int N = Br.size();
    for(int i = 0; i < N; i++){
        int v = Br[i].adj_;
        if (adj_mat[u][v] == 0 && adj_mat[v][u] == 0){
            QPointF to = P[v];
            QGraphicsItemGroup* G = draw_branch(Br[i], from, to,30.0,60.0);
            scene.addItem(G);
            adj_mat[u][v] = 1;
            adj_mat[v][u] = 1;
        }
    }

}

// Соединяет все узлы в цепи компонентами
void connect(QGraphicsScene& scene, Circuit C, std::vector<QPointF> P){
    // Таблица связей, между какими узлами рисовали или нет
    int N = C.getsize();
    std::vector<std::vector<int>> adj_mat(N, std::vector<int>(N, 0));

    for(int i = 0; i < N;i++){
        for(int j = 0; j < N; j++){
            adj_mat[i][j] = 0;
        }
    }
    for(int i = 0; i < N; i++){
        draw_adj(scene, C, i, P, adj_mat);
    }
}

class Design_Renderer{
public:
    void render(QGraphicsScene& scene, Circuit C){
        std::vector<QPointF> P = make_grid(scene,C);
        connect(scene,C,P);
    }
};
