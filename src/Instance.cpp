#include "Instance.h"

#include "Cell.h"
#include "Net.h"
#include "Term.h"

namespace Netlist {

Instance::Instance(Cell *owner, Cell *model, const std::string &name)
    : owner_(owner), masterCell_(model) // C'est le model
      ,
      name_(name) {
  const std::vector<Term *> &terms = model->getTerms();

  // Copy all terms
  for (unsigned int i = 0; i < terms_.capacity(); i++) {
    if (terms_[i]) {
      Term *copyTerm = new Term(this, terms_[i]);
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
  for (size_t i = 0; i < terms_.size(); i++) {
    if (terms_[i]->getName() == name) {
      return terms_[i];
    }
  }
  return nullptr;
}

Point Instance::getPosition() const { return position_; }

bool Instance::connect(const std::string &name, Net *fil) {
  for (size_t i = 0; i < terms_.size(); i++) {
    if (terms_[i]->getName() == name) {
      terms_[i]->setNet(fil);
      return true;
    }
  }

  return false;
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
  position_.setX(p.getX());
  position_.setY(p.getY());
}
void Instance::setPosition(int x, int y) {
  position_.setX(x);
  position_.setY(y);
}

} // namespace Netlist
