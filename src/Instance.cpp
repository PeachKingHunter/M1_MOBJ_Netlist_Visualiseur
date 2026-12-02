#include "Instance.h"

namespace Netlist {

Instance::Instance(Cell *owner, Cell *model, const std::string &) {} // TODO
Instance::~Instance() {}                                             // TODO

const std::string &Instance::getName() const { return name_; }
Cell *Instance::getMasterCell() const { return masterCell_; }
Cell *Instance::getCell() const { return owner_; }
const std::vector<Term *> &Instance::getTerms() const { return terms_; }
Term *Instance::getTerm(const std::string &) const { return nullptr; } // TODO
Point Instance::getPosition() const { return position_; }

bool Instance::connect(const std::string &name, Net *) { return false; } // TODO
void Instance::add(Term *) {} // TODO
void Instance::remove(Term *) {} // TODO

void Instance::setPosition(const Point &p) {
  position_.setX(p.getX());
  position_.setY(p.getY());
}
void Instance::setPosition(int x, int y) {
  position_.setX(x);
  position_.setY(y);
}

} // namespace Netlist
