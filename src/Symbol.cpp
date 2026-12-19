#include "Symbol.h"

namespace Netlist {

Symbol::Symbol(Cell *cell) {} // TODO
Symbol::~Symbol() {} // TODO
Cell *Symbol::getCell() const { return nullptr;} // TODO
Box Symbol::getBoundingBox() const {return Box();} // TODO
Point Symbol::getTermPosition(Term *) const {return Point();} // TODO
TermShape *Symbol::getTermShape(Term *) const {return nullptr;} // TODO
void Symbol::add(Shape *) {} // TODO
void Symbol::remove(Shape *) {} // TODO
void Symbol::toXml(std::ostream &) const {} // TODO
Symbol* Symbol::fromXml ( Cell*cell, xmlTextReaderPtr ) { // TODO mais surement donnée
  return new Symbol(cell);
}

} // namespace Netlist
