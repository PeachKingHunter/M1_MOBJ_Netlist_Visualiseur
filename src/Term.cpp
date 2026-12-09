#include "Term.h"
#include "Cell.h"
#include "Net.h"
#include <ostream>
#include "Instance.h"
#include <ostream>

namespace Netlist {

Term::Term(Cell *cell, const std::string &name, Direction direction)
    : owner_(cell), name_(name), direction_(direction),
      type_(Term::Type::External), net_(nullptr), node_(this) {
        cell->add(this);
      } // TODOK

Term::Term(Instance *instance, const Term *modelTerm)
    : owner_(instance), name_(modelTerm->name_),
      direction_(modelTerm->direction_), type_(Term::Type::Internal),
      net_(nullptr), node_(this, modelTerm->node_.getId()) {
      } // TODO

Term::~Term() {
  if (net_){
    net_->remove(&node_);
  }
  if (isInternal()){
    
  }
  else{

  }
} // TODO

void Term::setNet(Net * net) {
  if (!net)
    return;
  net_ = net; 
  net_->add(&node_);
}               // TODOK

void Term::setNet(const std::string &name) {net_ = new Net(getOwnerCell(), name, type_); net_->add(&node_);} // TODOK
void Term::setPosition(const Point &point) {
  this->node_.setPosition(point.getX(), point.getY());
}
void Term::setPosition(int x, int y) { this->node_.setPosition(x, y); }
Cell*              Term::getOwnerCell () const{
  if (isInternal()){
    return static_cast<Instance*>(owner_)->getCell();
  }
  else{
    return static_cast<Cell*>(owner_);
  }
};

void Term::toXml ( std::ostream& stream ) {
  std::cout <<  "    <term name=\"" << this->getName() << "\"" ;
  std::cout <<  " direction=\"" << (this->getDirection() == 1 ? "In" : "Out") << "/>" << std::endl;
}

} // namespace Netlist
