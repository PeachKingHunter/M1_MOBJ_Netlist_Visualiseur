#include "Net.h"

namespace Netlist {

Net::Net(Cell *, const std::string &, Term::Type) {} // TODO
Net::~Net() {}                                       // TODO

Cell *Net::getCell() const { return owner_; }
const std::string &Net::getName() const { return name_; }
unsigned int Net::getId() const { return id_; }
Term::Type Net::getType() const { return type_; }
const std::vector<Node *> &Net::getNodes() const { return nodes_; }

size_t Net::getFreeNodeId() const {
  for (long unsigned i = 0; i < nodes_.capacity(); i++) {
    if (nodes_[i] == nullptr)
      return nodes_[i]->getId();
  }
  return -1;
}

void Net::add(Node *node) { // TODO
  // size_t index = this->getFreeNodeId();
  // if (index == -1) {
  //     this->nodes.push_back(node);
  //     node.id_ = this.nodes_.capacity();
  //
  // } else {
  //     node.
  //
  // }
}

bool Net::remove(Node *) { return false; } // TODO
} // namespace Netlist
