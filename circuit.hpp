#pragma once
#include <vector>
#include <queue>
#include <memory>
#include <algorithm>
#include <iostream>
#include "elements.hpp"
#include "graph.hpp"

class Circuit: public Graph<Element>{
    using Graph<Element>::Graph;
};
