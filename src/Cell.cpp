// -*- explicit-buffer-name: "Cell.cpp<M1-MOBJ/4-5>" -*-

#include  <cstdlib>
#include  "Cell.h"
#include  "Term.h"
#include  "Net.h"
#include  "Instance.h"
#include <iostream>
#include <ostream>



namespace Netlist {

  using namespace std;


  vector<Cell*>  Cell::cells_;


  Cell* Cell::find ( const string& name )
  {
    for ( vector<Cell*>::iterator icell=cells_.begin() ; icell != cells_.end() ; ++icell ) {
      if ((*icell)->getName() == name) return *icell;
    }
    return NULL;
  }


  Cell::Cell ( const string& name )
    : name_     (name) 
    , terms_    ()
    , instances_()
    , nets_     ()
    , maxNetIds_(0)
  {
    if (find(name)) {
      cerr << "[ERROR] Attempt to create duplicate of Cell <" << name << ">.\n"
           << "        Aborting..." << endl;
      exit( 1 );
    }
    cells_.push_back( this );
  }


  Cell::~Cell ()
  {
    for ( vector<Cell*>::iterator icell=cells_.begin() ; icell != cells_.end() ; ++icell ) {
      if (*icell == this) {
        cells_.erase( icell );
        break;
      }
    }

    while ( not nets_     .empty() ) delete *nets_     .begin();
    while ( not instances_.empty() ) delete *instances_.begin();
    while ( not terms_    .empty() ) delete *terms_    .begin();
  }


  Instance* Cell::getInstance ( const std::string& name ) const
  {
    for ( vector<Instance*>::const_iterator iinst=instances_.begin() ; iinst != instances_.end() ; ++iinst ) {
      if ((*iinst)->getName() == name)  return *iinst;
    }
    return NULL;
  }


  Term* Cell::getTerm ( const std::string& name ) const
  {
    for ( vector<Term*>::const_iterator iterm=terms_.begin() ; iterm != terms_.end() ; ++iterm ) {
      if ((*iterm)->getName() == name)  return *iterm;
    }
    return NULL;
  }


  Net* Cell::getNet ( const std::string& name ) const
  {
    for ( vector<Net*>::const_iterator inet=nets_.begin() ; inet != nets_.end() ; ++inet ) {
      if ((*inet)->getName() == name)  return *inet;
    }
    return NULL;
  }


  void  Cell::setName ( const string& cellName )
  {
    if (cellName == name_) return;
    if (find(cellName) != NULL) {
      cerr << "[ERROR] Cell::setName() - New Cell name <" << cellName << "> already exists."<< endl;
      return;
    }
    name_ = cellName;
  }


  void  Cell::add ( Instance* instance )
  {
    if (getInstance(instance->getName())) {
      cerr << "[ERROR] Attemp to add duplicated instance <" << instance->getName() << ">." << endl;
      exit( 1 );
    }
    instances_.push_back( instance );
  }


  void  Cell::add ( Term* term )
  {
    if (getTerm(term->getName())) {
      cerr << "[ERROR] Attemp to add duplicated terminal <" << term->getName() << ">." << endl;
      exit( 1 );
    }
    terms_.push_back( term );
  }


  void  Cell::add ( Net* net )
  {
    if (getNet(net->getName())) {
      cerr << "[ERROR] Attemp to add duplicated Net <" << net->getName() << ">." << endl;
      exit( 1 );
    }
    nets_.push_back( net );
  }


  bool  Cell::connect ( const string& name, Net* net )
  {
    Term* term = getTerm( name );
    if (term == NULL) return false;
 
    term->setNet( net );
    return true;
  }


  void  Cell::remove ( Instance* instance )
  {
    for ( vector<Instance*>::iterator iinst=instances_.begin() ; iinst != instances_.end() ; ++iinst ) {
      if (*iinst == instance) instances_.erase( iinst );
    }
  }


  void  Cell::remove ( Term* term )
  {
    for ( vector<Term*>::iterator iterm=terms_.begin() ; iterm != terms_.end() ; ++iterm ) {
      if (*iterm == term) terms_.erase( iterm );
    }
  }


  void  Cell::remove ( Net* net )
  {
    for ( vector<Net*>::iterator inet=nets_.begin() ; inet != nets_.end() ; ++inet ) {
      if (*inet == net) nets_.erase( inet );
    }
  }


  unsigned int Cell::newNetId ()
  { return maxNetIds_++; }


  // TODO: ajouter les appelles à toXml pour les net / node
  void Cell::toXml ( ostream& stream ) {
    // Entête de cell
    cout << "<?xml version=\"1.0\"?>" << std::endl;
    cout << "<cell name=" << this->name_ << ">" << std::endl;

    // Chaque terms de cell
    cout <<  "  <terms>" << std::endl;
    for (unsigned int i=0; i<terms_.size(); i++) {
      Term *term = terms_[i];
      if (term) {
        cout <<  "    <term name=\"" << term->getName() << "\"" ;
        cout <<  " direction=\"" << (term->getDirection() == 1 ? "In" : "Out") << "/>" << std::endl;
      }
    }
    cout <<  "  </terms>" << std::endl;

    // Chaque instances de cell
    cout <<  "  <instances>" << std::endl;
    for (unsigned int i=0; i<instances_.size(); i++) {
      Instance *instance = instances_[i];
      if (instance) {
        cout << "    <instance name=\"" << instance->getName() << "\" ";
        cout << "mastercell=\"" << instance->getMasterCell()->getName() << "\" ";
        cout << "x=\"" << instance->getPosition().getX() << "\" ";
        cout << "y=\"" << instance->getPosition().getY() << "\"/>" << endl;
      }
    }
    cout <<  "  </instances>" << std::endl;

    // Cahque nets de cell
    cout <<  "  <nets>" << std::endl;
    for (unsigned int i=0; i<nets_.size(); i++) {
      Net *net = nets_[i];
      if (net) {
        cout << "    <net name=\"" << net->getName() << "\" type=\"" << (net->getType() == Term::Internal ? "Internal" : "External") << "\"/>" << endl;

        for (int i=0; i < net->getNodes().size(); i++) {
          if (net->getNodes()[i]) {
            net->getNodes()[i]->toXml(cout);
          }
        }
        
        cout <<  "    </net>" << std::endl;
      }
    }
    cout <<  "  </nets>" << std::endl;

    // Sortie de cell
    cout << "</cell>" << std::endl;
  }


}  // Netlist namespace.
