#pragma once
#include <memory>
#include <cmath>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>


enum class ElementType {Battery, Resistor, Source, Bulb, Capacitor, Inductor};

struct Element{
    ElementType type_;
    int number_;
    std::string name_;

    Element(ElementType type, int number, std::string name): type_(type), number_(number), name_(name){}
    virtual double conductance() const { return 0.0; }
    virtual double current_source() const { return 0.0; }
    virtual double voltage() const { return 0.0; }
    virtual ~Element()= default;
    void show(){
        std::cout << name_ << number_ <<  '\n';
    }
    static std::shared_ptr<Element> createFromSpice(const std::string& name, int number, double ch);
};


struct Battery : public Element{
    double voltage_;
    int count = 0;

    Battery(int number, double voltage, std::string name): Element(ElementType::Battery,number,name), voltage_(voltage){}
    double voltage() const override{
        return voltage_;
    }
};

struct Resistor : public Element{
    double resistance_;
    Resistor(int number, double resistance, std::string name): Element(ElementType::Resistor,number, name), resistance_(resistance){}
    double conductance() const override{
        return 1.0/resistance_;
    }
};

struct Source : public Element{
    double current_;
    Source(int number, double current, std::string name): Element(ElementType::Source,number, name), current_(current) {}
    double current_source() const override{
        return current_;
    }
};

struct Capacitor : public Element{
    double capacity_;
    Capacitor(int number, double capacity, std::string name): Element(ElementType::Capacitor,number,name), capacity_(capacity){}
};


struct Bulb : public Element{
    double resistance_;
    Bulb(int number, double resistance, std::string name): Element(ElementType::Bulb,number,name), resistance_(resistance){}
    double conductance() const override{
        return 1.0/resistance_;
    }
};

struct Inductor : public Element{
    double inductance_;
    double voltage_;
    Inductor(int number, double inductance, std::string name): Element(ElementType::Inductor,number,name), inductance_(inductance){}
    double voltage() const override{
        return 0.0;
    }
};

// Направленный элемент, имеет направление тока
struct DElement{
    std::shared_ptr<Element> el_;
    int dir_;
    DElement(std::shared_ptr<Element> el, int dir): el_(std::move(el)), dir_(dir){}
};

// Ветка, сочетает все направленные элементы между одной парой узлов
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
