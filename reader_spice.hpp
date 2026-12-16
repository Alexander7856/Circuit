#pragma once
#include <vector>
#include <string>
#include <sstream>
#include "reader.hpp"
#include <unordered_map>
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




class Spice_Reader : Design_Reader{
public:
    mutable std::set<int> s;

    int size(){
        return s.size();
    }

    std::vector<Parsed_Item> Parse(const std::string& text) const override {
        std::vector<Parsed_Item> buf;
        int num = 0;
        std::unordered_map<int,int> node_num;
        node_num[0] = 0;
        num++;

        std::istringstream stream(text);
        std::string line;

        while (std::getline(stream, line)) {
            if (line.empty()) continue;

            std::istringstream iss(line);
            std::string name;
            int from, to;
            double ch;
            iss >> name >> from >> to >> ch;
            s.insert(from);
            s.insert(to);
            auto add_if_none = [&](int node) -> void {
                auto [it, inserted] = node_num.try_emplace(node, num);
                if (inserted) num++;
            };

            std::shared_ptr<Element> E = Element::createFromSpice(name, num, ch);
            if (E) {

                add_if_none(from);
                add_if_none(to);
                int u = node_num[from], v = node_num[to];
                buf.emplace_back(u, E, v);

            }
        }

        return buf;
    }

};

