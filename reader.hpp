#include <vector>
#include <string>
#include <sstream>
#include "elements.hpp"
#include <list>
#include <queue>
#include <set>


std::shared_ptr<Element> Element::createFromSpice(const std::string& line, int number) {
    std::istringstream stream(line);
    std::string name, value;
    int from, to;

    // Проверка на адекватность ввода
    if (!(stream >> name >> from >> to >> value)) {
        return nullptr;
    }

    char type = name[0];
    switch (type) {
        case 'R':
            return std::make_shared<Resistor>(name, number, from, to, value);
        case 'V':
            return std::make_shared<Battery>(name, number, from, to, value);
        case 'C':
            return std::make_shared<Capacitor>(name, number, from, to, value);
        case 'L':
            return std::make_shared<Lamp>(name,number,from,to,value);
        // Если не удалось определить элемент, рисует просто прямоугольник как у резистора
        default:
            return std::make_shared<Resistor>(name, number, from, to, value);
    }
}



class Design_Reader{
    public:

    static std::vector<std::shared_ptr<Element>> Parse(const std::string& text,int &number_nodes){
        std::vector<std::shared_ptr<Element>> buf;
        int num = 0;
        std::set<int> S;
        std::istringstream stream(text);
        std::string line;
        while(std::getline(stream,line)){

            std::shared_ptr<Element> E = Element::createFromSpice(line, num);
            buf.push_back(E);
            S.insert(E->from);
            S.insert(E->to);
            num++;
        }
        number_nodes = S.size();
        return buf;
    }

};
