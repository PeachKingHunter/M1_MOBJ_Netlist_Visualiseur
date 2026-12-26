#include "Instance.h"

#include "Cell.h"
#include "Net.h"
#include "Symbol.h"
#include "Term.h"
#include <iostream>

namespace Netlist {

Instance::Instance(Cell *owner, Cell *model, const std::string &name)
      : owner_(owner)
      , masterCell_(model) // C'est le model
      , name_(name) 
  {
  const std::vector<Term *> &terms = model->getTerms();

  // Copy all terms
  for (unsigned int i = 0; i < terms.size(); i++) {
    if (terms[i]) {
      Term *copyTerm = new Term(this, terms[i]);
      terms_.push_back(copyTerm);
    } else {
      terms_.push_back(nullptr);
    }
  }

  // Ajout dans cell des instances
  owner->add(this);
}

Instance::~Instance() {
  // Delete all terms
  std::vector<Term *> &terms = terms_;
  for (auto p = terms.begin(); p != terms.end(); p++) {
    delete p.base();
  }
}

const std::string &Instance::getName() const { return name_; }
Cell *Instance::getMasterCell() const { return masterCell_; }
Cell *Instance::getCell() const { return owner_; }
const std::vector<Term *> &Instance::getTerms() const { return terms_; }

Term *Instance::getTerm(const std::string &name) const {
  for (size_t i = 0; i < terms_.capacity(); i++) {
    if (terms_[i] && terms_[i]->getName() == name) {
      return terms_[i];
    }
  }
  return nullptr;
}

Point Instance::getPosition() const { return position_; }

bool Instance::connect(const std::string &name, Net *fil) {
  Term *term = getTerm(name);
  if (term == NULL)
    return false;

  term->setNet(fil);
  return true;
}

void Instance::add(Term *term) { terms_.push_back(term); }

void Instance::remove(Term *term) {
  for (size_t i = 0; i < terms_.size(); i++) {
    if (terms_[i]->getName() == term->getName()) {
      terms_[i] = terms_[terms_.size() - 1];
      terms_.pop_back();
      return;
    }
  }
}

void Instance::setPosition(const Point &p) {
  // Position de l'instance
  position_.setX(p.getX());
  position_.setY(p.getY());

  Symbol *symbol = masterCell_->getSymbol();

  for (auto term = terms_.begin(); term < terms_.end(); term++) {
    // Récup la position du term dans symbol
    Point posTermRelativeSymbole = symbol->getTermPosition(*term);

    posTermRelativeSymbole.translate(p); // Ajout de la pos de l'instance
    (*term)->setPosition(posTermRelativeSymbole); // Affecte le term de l'instance
  }
}
void Instance::setPosition(int x, int y) {
  position_.setX(x);
  position_.setY(y);
}

void Instance::toXml(std::ostream &stream) {
  std::cout << "    <instance name=\"" << this->getName() << "\" ";
  std::cout << "mastercell=\"" << this->getMasterCell()->getName() << "\" ";
  std::cout << "x=\"" << this->getPosition().getX() << "\" ";
  std::cout << "y=\"" << this->getPosition().getY() << "\"/>" << std::endl;
}

Instance *Instance::fromXml(Cell *cell, xmlTextReaderPtr reader) {
  const xmlChar *instanceTag =
      xmlTextReaderConstString(reader, (const xmlChar *)"instance");
  const xmlChar *nodeName = xmlTextReaderConstLocalName(reader);

  if (instanceTag == nodeName) {
    std::string instanceName = xmlCharToString(
        xmlTextReaderGetAttribute(reader, (const xmlChar *)"name"));
    std::string masterCellName = xmlCharToString(
        xmlTextReaderGetAttribute(reader, (const xmlChar *)"mastercell"));

    if (instanceName.empty() or masterCellName.empty()) {
      std::cerr << "[ERROR] \"name\" or \"masterCell\" attribute missing in "
                   "<Term> tag (line:"
                << xmlTextReaderGetParserLineNumber(reader) << ")."
                << std::endl;
      return NULL;
    }

    Cell *masterCell = Cell::find(masterCellName);
    if (not masterCell) {
      std::cerr << "[ERROR] Instance <" << instanceName
                << "> with unknown master Cell <" << masterCellName
                << "> (line:" << xmlTextReaderGetParserLineNumber(reader)
                << ")." << std::endl;
      return NULL;
    }

    Instance *instance = new Instance(cell, masterCell, instanceName);
    int x = 0;
    int y = 0;
    if (xmlGetIntAttribute(reader, "x", x) and
        xmlGetIntAttribute(reader, "y", y)) {
      instance->setPosition(x, y);
    }

    return instance;
  }

  std::cerr << "[ERROR] Instance::fromXml(): Unknown or misplaced tag <"
            << nodeName
            << "> (line:" << xmlTextReaderGetParserLineNumber(reader) << ")."
            << std::endl;
  return NULL;
}

} // namespace Netlist
