#pragma once
#include <vector>
#include <string>
#include <sstream>
#include "elements.hpp"
#include <set>


std::shared_ptr<Element> Element::createFromSpice(const std::string& name, int number, double ch) {
    char type = name[0];
    switch (type) {
        case 'R':
            return std::make_shared<Resistor>(number, ch, name);
        case 'V':
            return std::make_shared<Battery>(number, ch, name);
        case 'C':
            return std::make_shared<Capacitor>(number, ch, name);
        case 'B':
            return std::make_shared<Bulb>(number, ch, name);
        case 'I':
            return std::make_shared<Source>(number, ch, name);
        case 'L':
            return std::make_shared<Inductor>(number, ch, name);
        // Если не удалось определить элемент, рисует просто прямоугольник как у резистора
        default:
            return std::make_shared<Resistor>(number, ch, name);
    }
}

struct Parsed_Item{
    int from;
    std::shared_ptr<Element> el;
    int to;
    Parsed_Item(int from, std::shared_ptr<Element> el, int to): from(from), el(std::move(el)), to(to){}
};


class Design_Reader{
    public:

    static std::vector<Parsed_Item> Parse(const std::string& text,int &number_nodes){
        std::vector<Parsed_Item> buf;
        int num = 0;
        std::set<int> S;
        std::istringstream stream(text);
        std::string line;

        while (std::getline(stream, line)) {
            if (line.empty()) continue;

            std::istringstream iss(line);
            std::string name;
            int from, to;
            double ch;
            iss >> name >> from >> to >> ch;

            std::shared_ptr<Element> E = Element::createFromSpice(name, num, ch);
            if (E) {
                buf.emplace_back(from, E, to);
                S.insert(from);
                S.insert(to);
                num++;
            }
        }
        number_nodes = S.size();
        return buf;
    }

};
