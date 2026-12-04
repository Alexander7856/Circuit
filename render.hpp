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
#include "circuit.hpp"

// Создаёт сетку из узлов
std::vector<QPointF> make_grid(QGraphicsScene& scene, Circuit C){
    auto layers = C.oriented_BFS();
    std::vector<QPointF> P(C.getsize());
    int M = layers.size();
    for(int i = 0; i < M; i++){
        int N = layers[i].size();
        for(int j = 0; j < N; j++){
            int x = i * 300;
            int y = j * 200;

            QPointF p(x, y);
            P[layers[i][j]] = p;
            scene.addEllipse(x - 5, y - 5, 10, 10, QPen(Qt::black), QBrush(Qt::black));
            QGraphicsTextItem* text = new QGraphicsTextItem(QString::number(layers[i][j]));
            text->setPos(x,y-20);
            scene.addItem(text);
        }
    }
    return P;
}
// Рисует группу параллельно подключенных элементов между двумя узлами start, end
QGraphicsItemGroup* create_parallel_group(const Circuit& C,
                                          std::vector<std::shared_ptr<Element>> comps,
                                          QPointF start,
                                          QPointF end,
                                          double offset_x = 0.0,
                                          double offset_y = 0.0) {
    QGraphicsItemGroup* group = new QGraphicsItemGroup();

    int n = comps.size();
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
        QGraphicsItemGroup* el = comps[i]->draw(y);
        el->setPos(length/2.0-box_w/2.0,0);
        group->addToGroup(el);

        // Подпись
        QGraphicsTextItem* text = new QGraphicsTextItem(QString::fromStdString(comps[i]->name));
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

// Рисует между парой узлов все компоненты
void draw_between(QGraphicsScene& scene, const Circuit& C, int num1, int num2, QPointF a, QPointF b,double j, double N) {
    std::vector<std::shared_ptr<Element>> comps;
    // Находит все инцидентые обоим вершинам одновременно рёбра
    for (int i = 0; i < C.adj_list[num1].size(); i++) {
        std::shared_ptr<Element> e = C.edges[C.adj_list[num1][i]];
        if (e->to == num2) {
            comps.push_back(e);
        }
    }

    if (comps.empty()) return;

    QGraphicsItemGroup* G = create_parallel_group(C, comps, a, b,30.0,60.0);
    scene.addItem(G);
}

// Соединяет все узлы в цепи компонентами
void connect(QGraphicsScene& scene,Circuit C,std::vector<QPointF> P){
    // Таблица связей, между какими узлами рисовали или нет
    int N = C.getsize();
    int drawn[C.size][C.size];
    for(int i = 0; i < C.size;i++){
        for(int j = 0; j < C.size; j++){
            drawn[i][j] = 0;
        }
    }
    for (int i = 0; i < C.size; i++){
        int N = C.adj_list[i].size();
        for(int j = 0; j < N; j++){
            int curr = C.adj_list[i][j];

            int neighbour = C.edges[curr]->to;
            // Нарисовать между парой узлов, если ещё не рисовали
            if (drawn[i][neighbour] == 0){
                draw_between(scene,C,i,neighbour,P[i],P[neighbour],(double)j,(double)N);
                drawn[i][neighbour] = 1;
            }
        }
    }
}

template<typename T>
class Design_Renderer{
public:
    void render(QGraphicsScene& scene, Circuit C){
        std::vector<QPointF> P = make_grid(scene,C);
        connect(scene,C,P);
    }
};

