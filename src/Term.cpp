#include "Term.h"
#include "Cell.h"
#include "Net.h"
#include <ostream>

namespace Netlist {

Term::Term(Cell *cell, const std::string &name, Direction direction)
    : owner_(cell), name_(name), direction_(direction),
      type_(Term::Type::External), net_(nullptr), node_(this, -1) {} // TODO

Term::Term(Instance *instance, const Term *modelTerm)
    : owner_(instance), name_(modelTerm->name_),
      direction_(modelTerm->direction_), type_(Term::Type::Internal),
      net_(nullptr), node_(this, modelTerm->getNet()->getId()) {} // TODO

Term::~Term() {} // TODO

void Term::setNet(Net *) {}               // TODO
void Term::setNet(const std::string &) {} // TODO
void Term::setPosition(const Point &point) {
  this->node_.setPosition(point.getX(), point.getY());
}
void Term::setPosition(int x, int y) { this->node_.setPosition(x, y); }

} // namespace Netlist
