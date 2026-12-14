#include "Shape.h"

namespace Netlist {

Shape::Shape(Symbol *s) : owner_(s) { owner_->add(this); }

Shape::~Shape() { owner_->remove(this); }

} // namespace Netlist
