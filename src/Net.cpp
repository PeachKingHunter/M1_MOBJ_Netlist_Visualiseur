#include "Net.h"
#include "Cell.h"

namespace Netlist {

Net::Net(Cell * owner,const std::string &name, Term::Type type)
 : owner_(owner),
 name_(name),
 type_(type),
 id_(owner->newNetId()),
 nodes_ ()
 {} // TODOK
Net::~Net()
 {} // TODO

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
 return nodes_.capacity();
}

void Net::add(Node *node) { 
 
 size_t index = this->getFreeNodeId();
 if (index != nodes_.capacity()) {
 this->nodes_.push_back(node);
 }
}

bool Net::remove(Node * node) { 
 for (long unsigned i = 0; i < nodes_.capacity(); i++ ){
 if (nodes_[i]->getId() == node->getId()){
 nodes_[i] = nullptr; // peut etre qu'il faut supp le node aussi autre part
 return true;
 }
 }
 return false;

 } // TODOK
} // namespace Netlist
