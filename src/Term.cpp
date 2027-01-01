#include "Term.h"
#include "Cell.h"
#include "Net.h"
#include <iostream>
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
  stream <<  "    <term name=\"" << this->getName() << "\"" ;
  stream <<  " direction=\"" << (this->getDirection() == 1 ? "In" : "Out") << "\"" ;
  stream <<  " x=\"" << getPosition().getX() << "\"";
  stream <<  " y=\"" << getPosition().getY() << "\"";
  stream << " />" << std::endl;
  // std::cout << this->getDirection();
}


Term::Type Term::toType (std::string) { // TODO
  return Term::Type::External;
  // return Term::Type::Internal;
}

  Term* Term::fromXml ( Cell* cell, xmlTextReaderPtr reader )
  {
    const xmlChar* termTag  = xmlTextReaderConstString        ( reader, (const xmlChar*)"term" );
    const xmlChar* nodeName = xmlTextReaderConstLocalName     ( reader );

    if (termTag == nodeName) {
      std::string termName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name"      ) );
      std::string  dirName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"direction" ) );

      if (termName.empty()) {
        std::cerr << "[ERROR] \"name\" attribute missing in <Term> tag (line:"
             << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;
        return NULL;
      }
      if (dirName.empty()) {
        std::cerr << "[WARNING] Missing \"direction\" attribute on <" << termName << "> of Cell <"
             << cell->getName() << ">." << std::endl;
        dirName = "In";
      }

      Term* term = new Term ( cell, termName, toDirection(dirName) );

      int x = 0;
      int y = 0;
      if (   xmlGetIntAttribute( reader, "x", x )
         and xmlGetIntAttribute( reader, "y", y )) {
        term->setPosition( x, y );
      }

      return term;
    }

    std::cerr << "[ERROR] Unknown or misplaced tag <" << nodeName << "> (line:"
         << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;
    return NULL;
  }

  Term::Direction    Term::toDirection ( std::string dir) {
    if (dir == "Out")
      return Term::Direction::Out;

    if (dir == "In")
      return Term::Direction::In; 

    return Term::Direction::Unknown; // TODO
  }


} // namespace Netlist
