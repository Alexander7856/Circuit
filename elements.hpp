#pragma once
#include <memory>
#include <cmath>
#include <vector>
#include <string>
#include "qpen.h"
#include <iostream>
#include <sstream>
#include <QGraphicsItemGroup>
#include <QGraphicsRectItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QGraphicsEllipseItem>
#include <QBrush>
#include <QPointF>


struct Element{
    std::string type_;
    int number_;

    Element(std::string type, int number): type_(type), number_(number){}
    virtual double conductance() const { return 0.0; }
    virtual double current_source() const { return 0.0; }
    virtual ~Element()= default;
    void show(){
        std::cout << type_ << number_ <<  '\n';
    }
    virtual QGraphicsItemGroup* draw(double y) = 0;
    static std::shared_ptr<Element> createFromSpice(const std::string& name, int number, double ch);
};


struct Battery : public Element{
    double voltage_;
    int count = 0;

    Battery(int number, double voltage): Element("Battery",number), voltage_(voltage){}
    double conductance() const override{
        return 1.0 / 1e-6;
    }
    double current_source() const override{
        return voltage_;
    }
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
    double resistance_;
    Resistor(int number, double resistance): Element("Resistor",number), resistance_(resistance){}
    double conductance() const override{
        return 1.0/resistance_;
    }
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

    double capacity_;
    Capacitor(int number, double capacity): Element("Capacitor",number), capacity_(capacity){}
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
    double power_;
    Lamp(int number, double power): Element("Lamp",number), power_(power){}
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

struct DElement{
    std::shared_ptr<Element> el_;
    int dir_;
    DElement(std::shared_ptr<Element> el, int dir): el_(std::move(el)), dir_(dir){}
};

struct Branch{
    int adj_;
    std::vector<DElement> edge_;
    explicit Branch(int adj): adj_(adj){}
    Branch(int adj, std::vector<DElement> t): adj_(adj), edge_(std::move(t)) {}
    void push_element(std::shared_ptr<Element> el, int dir){
        DElement del(el,dir);
        edge_.push_back(del);
    }
};
