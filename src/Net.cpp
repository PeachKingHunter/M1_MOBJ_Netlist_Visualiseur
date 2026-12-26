#include "Net.h"
#include "Cell.h"
#include "Line.h"

namespace Netlist {

Net::Net(Cell * owner,const std::string &name, Term::Type type)
   : owner_(owner)
   , name_(name)
   , id_(owner->newNetId())
   , type_(type)
   , nodes_ ()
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

Node *Net::getNode (unsigned int id) const {
  for (auto node : nodes_) {
    if (node->getId() == id)
      return node;
  }
  return nullptr;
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
  for (long unsigned int i=0; i < this->getNodes().size(); i++) {
    if (this->getNodes()[i]) {
      this->getNodes()[i]->toXml(std::cout);
    }
  }
  std::cout <<  "    </net>" << std::endl;
}

  Net* Net::fromXml ( Cell* cell, xmlTextReaderPtr reader )
  {
    const xmlChar* netTag   = xmlTextReaderConstString   ( reader, (const xmlChar*)"net" );
    const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );
    Net*           net      = NULL;

    if (netTag == nodeName) {
      std::string netName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name" ) );
      std::string netType = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"type" ) );

      if (netName.empty() or netType.empty()) {
        std::cerr << "[ERROR] \"name\" or \"type\" attribute missing in <net> tag (line:"
             << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;
        return NULL;
      }

      net = new Net ( cell, netName, Term::toType(netType) );

      while ( true ) {
        int status = xmlTextReaderRead(reader);
        if (status != 1) {
          if (status != 0) {
            std::cerr << "[ERROR] Net::fromXml(): Unexpected termination of the XML parser." << std::endl;
          }
          break;
        }
        
        switch ( xmlTextReaderNodeType(reader) ) {
          case XML_READER_TYPE_COMMENT:
          case XML_READER_TYPE_WHITESPACE:
          case XML_READER_TYPE_SIGNIFICANT_WHITESPACE:
            continue;
        }
        
        const xmlChar* nodeName = xmlTextReaderConstLocalName     ( reader );

        if (nodeName == netTag) {
          if (xmlTextReaderNodeType(reader) != XML_READER_TYPE_END_ELEMENT) {
            std::cerr << "[ERROR] No closing </net> tag (line:"
                 << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;
          }
          break;
        }

        if (Node::fromXml(net,reader)) continue;
        if (Line::fromXml(net,reader)) continue;  // TME7

        std::cerr << "[ERROR] Net::fromXml(): Unknown or misplaced tag <" << nodeName << "> (line:"
             << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;
        return net;
      }
    } else
      std::cerr << "[ERROR] Net::fromXml(): Unknown or misplaced tag <" << nodeName << "> (line:"
           << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;

    return net;
  }



} // namespace Netlist
