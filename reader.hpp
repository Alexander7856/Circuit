#pragma once
#include <memory>
#include <vector>
#include "elements.hpp"

struct Parsed_Item{
    int from;
    std::shared_ptr<Element> el;
    int to;
    Parsed_Item(int from, std::shared_ptr<Element> el, int to): from(from), el(std::move(el)), to(to){}
};

class Design_Reader{
public:
    virtual ~Design_Reader() = default;
    virtual std::vector<Parsed_Item> Parse(const std::string& text) const = 0;
};
