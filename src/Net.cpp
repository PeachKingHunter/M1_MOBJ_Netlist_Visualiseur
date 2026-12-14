#include "Net.h"
#include "Cell.h"

namespace Netlist {

Net::Net(Cell * owner,const std::string &name, Term::Type type)
 : owner_(owner),
 name_(name),
 type_(type),
 id_(owner->newNetId()),
 nodes_ ()
 {
  owner->add(this);
 } // TODOK
Net::~Net()
 {} // TODO

Cell *Net::getCell() const { return owner_; }
const std::string &Net::getName() const { return name_; }
unsigned int Net::getId() const { return id_; }
Term::Type Net::getType() const { return type_; }
const std::vector<Node *> &Net::getNodes() const { return nodes_; }

Node *Net::getNode (int id) const { // TODO

}

size_t Net::getFreeNodeId() const {
  for (long unsigned i = 0; i < nodes_.size(); i++) {
    if (nodes_[i] == nullptr)
      // return nodes_[i]->getId();
      return i;
  }
  return nodes_.capacity();
}

void Net::add(Node *node) { 
  size_t index = this->getFreeNodeId();
  if (index != nodes_.capacity()) {
    nodes_.push_back(node);
    node->setId(index);
  } else {
    nodes_.push_back(node);
    node->setId(index);
  }
}

void  Net::add ( Line* line )
{ if (line) lines_.push_back( line ); }

bool Net::remove(Node * node) { 
  for (long unsigned i = 0; i < nodes_.capacity(); i++ ){
    if (nodes_[i]->getId() == node->getId()){
      nodes_[i] = nullptr; // peut etre qu'il faut supp le node aussi autre part
      return true;
    }
  }
  return false;

} // TODOK
  
bool  Net::remove ( Line* line )
{
  if (line) {
    for ( std::vector<Line*>::iterator il = lines_.begin()
        ; il != lines_.end() ; ++il ) {
      if (*il == line) {
        lines_.erase( il );
        return true;
      }
    }
  }
  return false;
}

void Net::toXml ( std::ostream& stream ) const {
  std::cout << "    <net name=\"" << this->getName() << "\"";
  std::cout << "type=\"" << (this->getType() == Term::Internal ? "Internal" : "External") << "\"/>" << std::endl;
  for (int i=0; i < this->getNodes().size(); i++) {
    if (this->getNodes()[i]) {
      this->getNodes()[i]->toXml(std::cout);
    }
  }
  std::cout <<  "    </net>" << std::endl;
}

} // namespace Netlist
