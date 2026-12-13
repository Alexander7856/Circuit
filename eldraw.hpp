#pragma once
#include <QGraphicsItemGroup>
#include <QGraphicsRectItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QGraphicsEllipseItem>
#include <QBrush>
#include <QPointF>
#include <QPen>
#include "elements.hpp"

QGraphicsItemGroup * draw_resistor(){
    QPen wirePen(Qt::black, 1);
    double length = 60.0;
    QGraphicsItemGroup* group = new QGraphicsItemGroup;
    QGraphicsRectItem* rect = new QGraphicsRectItem(0,0-15,length,30);
    rect->setBrush(QBrush(Qt::white));
    rect->setPen(wirePen);
    group->addToGroup(rect);
    return group;
}

QGraphicsItemGroup * draw_battery(int dir){
    QGraphicsItemGroup* group = new QGraphicsItemGroup;
    double length = 60.0;
    double dlen = length/8.0;
    QPen wirePen(Qt::black, 1);
    QGraphicsLineItem* pos_end = new QGraphicsLineItem(0,0,3*dlen,0);
    QGraphicsLineItem* neg_end = new QGraphicsLineItem(5*dlen,0,length,0);
    QGraphicsLineItem* pos = new QGraphicsLineItem(dlen*(4-dir),0-30,dlen*(4-dir),0+30);
    QGraphicsLineItem* neg = new QGraphicsLineItem(dlen*(4+dir),0-15,dlen*(4+dir),0+15);
    pos_end->setPen(wirePen);
    neg_end->setPen(wirePen);
    pos->setPen(wirePen);
    neg->setPen(wirePen);
    group->addToGroup(pos_end);
    group->addToGroup(neg_end);
    group->addToGroup(pos);
    group->addToGroup(neg);
    return group;
}

QGraphicsItemGroup * draw_capacitor(){
    double length = 60.0;
    QPen wirePen(Qt::black, 1);
    QGraphicsItemGroup* group = new QGraphicsItemGroup;
    QGraphicsLineItem* pos_end = new QGraphicsLineItem(0,0,length*(1.0/8.0),0);
    QGraphicsLineItem* neg_end = new QGraphicsLineItem(length*(3.0/8.0),0,length,0);
    QGraphicsLineItem* pos = new QGraphicsLineItem(length*(1.0/8.0),0-30,length*(1.0/8.0),0+30);
    QGraphicsLineItem* neg = new QGraphicsLineItem(length*(3.0/8.0),0-30,length*(3.0/8.0),0+30);
    pos_end->setPen(wirePen);
    neg_end->setPen(wirePen);
    pos->setPen(wirePen);
    neg->setPen(wirePen);
    group->addToGroup(pos_end);
    group->addToGroup(neg_end);
    group->addToGroup(pos);
    group->addToGroup(neg);
    return group;
}

QGraphicsItemGroup * draw_bulb(){
    double radius = 30.0;
    double intersection_p = radius*(1.0+std::sqrt(2.0))/std::sqrt(2.0);
    QPen wirePen(Qt::black, 1);
    QGraphicsItemGroup* group = new QGraphicsItemGroup;

    auto* circle = new QGraphicsEllipseItem(0, -radius, 2*radius, 2*radius);
    circle->setPen(wirePen);
    circle->setBrush(QBrush(Qt::white));
    QGraphicsLineItem* diag1 = new QGraphicsLineItem(intersection_p,0 + intersection_p-radius, 2*radius-intersection_p,0+ radius-intersection_p);
    QGraphicsLineItem* diag2 = new QGraphicsLineItem(intersection_p,0+ radius - intersection_p, 2*radius-intersection_p,0+intersection_p-radius);


    diag1->setPen(wirePen);
    diag2->setPen(wirePen);
    group->addToGroup(circle);
    group->addToGroup(diag1);
    group->addToGroup(diag2);

    return group;
}

QGraphicsItemGroup* draw_inductor() {
    double length = 60.0;
    double radius = length / 8.0;
    QPen wirePen(Qt::black, 1);
    QGraphicsItemGroup* group = new QGraphicsItemGroup;

    for (int i = 0; i < 4; ++i) {
        QGraphicsEllipseItem* arc = new QGraphicsEllipseItem(i * 2 * radius, -radius, 2 * radius, 2 * radius);
        arc->setStartAngle(180 * 16);
        arc->setSpanAngle(-180 * 16);

        arc->setPen(wirePen);
        group->addToGroup(arc);
    }
    QGraphicsLineItem* wire = new QGraphicsLineItem(0.0,0.0,length,0.0);
    QPen whitePen(Qt::white, 1);
    wire->setPen(whitePen);
    group->addToGroup(wire);

    return group;
}

#include <QGraphicsPolygonItem>
#include <QPolygonF>

QGraphicsItemGroup* draw_current_source(int dir) {
    const double r = 30.0;
    const double cx = r;
    QPen pen(Qt::black, 1);
    auto* group = new QGraphicsItemGroup;

    auto* circle = new QGraphicsEllipseItem(0, -r, 2*r, 2*r);
    circle->setPen(pen);
    circle->setBrush(QBrush(Qt::white));

    group->addToGroup(circle);

    const double sgn = dir >= 0 ? 1.0 : -1.0;
    const double half = 18.0;
    const double head_len = 10.0;
    const double head_w = 6.0;

    const QPointF tail(cx - sgn * half, 0);
    const QPointF tip(cx + sgn * half, 0);
    const double base_x = tip.x() - sgn * head_len;

    auto* shaft = new QGraphicsLineItem(tail.x(), 0, base_x, 0);
    shaft->setPen(pen);
    group->addToGroup(shaft);

    QPolygonF head;
    head << tip << QPointF(base_x, 0 - head_w) << QPointF(base_x, 0 + head_w);
    auto* head_item = new QGraphicsPolygonItem(head);
    head_item->setPen(pen);
    head_item->setBrush(Qt::black);
    group->addToGroup(head_item);

    return group;
}

QGraphicsItemGroup* draw(double y, const DElement& del){
    ElementType type = del.el_->type_;
    switch(type){
        case ElementType::Battery: return draw_battery(del.dir_);
        case ElementType::Resistor: return draw_resistor();
        case ElementType::Capacitor: return draw_capacitor();
        case ElementType::Bulb: return draw_bulb();
        case ElementType::Source: return draw_current_source(del.dir_);
        case ElementType::Inductor: return draw_inductor();
    }
    return draw_resistor();
}

