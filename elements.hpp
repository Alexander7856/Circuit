#pragma once
#include "qpen.h"
#include <iostream>
#include <sstream>
#include <string.h>
#include <QGraphicsItemGroup>
#include <QGraphicsRectItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QGraphicsEllipseItem>
#include <QBrush>
#include <QPointF>

struct Edge{
    int from;
    int to;
    Edge(int l = 0, int r = 0) : from(l), to(r) {}
};

struct Element: public Edge{
    std::string name;
    std::string ch;
    int number;
    Element(std::string na, int n, int l, int r, std::string c): name(na), number(n), ch(c),Edge(l,r){}
    virtual ~Element()= default;
    void show(){
        std::cout << name << " " << number << " " << from << " " << to << " " << ch << '\n';
    }
    virtual QGraphicsItemGroup* draw(double y) = 0;
    static std::shared_ptr<Element> createFromSpice(const std::string& line, int number);
};


struct Battery : public Element{
    Battery(std::string na, int n, int l, int r, std::string c): Element(na,n,l,r,c){}
    QGraphicsItemGroup* draw(double y) override{
        QGraphicsItemGroup* group = new QGraphicsItemGroup;
        double length = 60.0;
        QPen wirePen(Qt::black, 1);
        QGraphicsLineItem* pos_end = new QGraphicsLineItem(0,y,length*(3.0/8.0),y);
        QGraphicsLineItem* neg_end = new QGraphicsLineItem(length*(5.0/8.0),y,length,y);
        QGraphicsLineItem* pos = new QGraphicsLineItem(length*(5.0/8.0),y-30,length*(5.0/8.0),y+30);
        QGraphicsLineItem* neg = new QGraphicsLineItem(length*(3.0/8.0),y-15,length*(3.0/8.0),y+15);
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
};

struct Resistor : public Element{
    Resistor(std::string na, int n, int l, int r, std::string c): Element(na,n,l,r,c){}
    QGraphicsItemGroup* draw(double y) override{
        QPen wirePen(Qt::black, 1);
        double length = 60.0;
        QGraphicsItemGroup* group = new QGraphicsItemGroup;
        QGraphicsRectItem* rect = new QGraphicsRectItem(0,y-15,length,30);
        rect->setPen(wirePen);
        group->addToGroup(rect);
        return group;
    }
};


struct Capacitor : public Element{
    Capacitor(std::string na, int n, int l, int r, std::string c): Element(na,n,l,r,c){}
    QGraphicsItemGroup* draw(double y) override{
        double length = 60.0;
        QPen wirePen(Qt::black, 1);
        QGraphicsItemGroup* group = new QGraphicsItemGroup;
        QGraphicsLineItem* pos_end = new QGraphicsLineItem(0,y,length*(1.0/8.0),y);
        QGraphicsLineItem* neg_end = new QGraphicsLineItem(length*(3.0/8.0),y,length,y);
        QGraphicsLineItem* pos = new QGraphicsLineItem(length*(1.0/8.0),y-30,length*(1.0/8.0),y+30);
        QGraphicsLineItem* neg = new QGraphicsLineItem(length*(3.0/8.0),y-30,length*(3.0/8.0),y+30);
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
};

struct Lamp : public Element{
    Lamp(std::string na, int n, int l, int r, std::string c): Element(na,n,l,r,c){}
    QGraphicsItemGroup* draw(double y) override{
        double radius = 30.0;
        double intersection_p = radius*(1.0+std::sqrt(2.0))/std::sqrt(2.0);
        QPen wirePen(Qt::black, 1);
        QGraphicsItemGroup* group = new QGraphicsItemGroup;
        QGraphicsEllipseItem* circle = new QGraphicsEllipseItem(0, y - radius, 2*radius, 2*radius);
        QGraphicsLineItem* diag1 = new QGraphicsLineItem(intersection_p,y + intersection_p-radius, 2*radius-intersection_p,y+ radius-intersection_p);
        QGraphicsLineItem* diag2 = new QGraphicsLineItem(intersection_p,y+ radius - intersection_p, 2*radius-intersection_p,y+intersection_p-radius);

        circle->setPen(wirePen);
        diag1->setPen(wirePen);
        diag2->setPen(wirePen);
        group->addToGroup(circle);
        group->addToGroup(diag1);
        group->addToGroup(diag2);

        return group;
    }
};
