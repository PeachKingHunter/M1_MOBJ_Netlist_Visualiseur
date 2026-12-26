#pragma once


#ifndef NETLIST_NET_H
#define NETLIST_NET_H

#include "XmlUtil.h"
#include <ostream>
#include "Term.h"

namespace Netlist {

  // Les *forward declarations* des autres objets de la
  // structure de données sont mis *à l'intérieur* du namespace.
  class Instance;
  //class Term;
  class Cell;

  class Net {
    private:
        Cell*               owner_;
        std::string         name_;
        unsigned int        id_;
        Term::Type          type_;
        std::vector<Node*>  nodes_;
        std::vector<Line*> lines_;
    public:
        Net     ( Cell*, const std::string&, Term::Type );
        ~Net     ();
    public:
        Cell*                     getCell       () const;
        const std::string&        getName       () const;
        unsigned int              getId         () const;
        Term::Type                getType       () const;
        const std::vector<Node*>& getNodes      () const;
        Node *getNode      (unsigned int id) const;
        size_t                    getFreeNodeId () const;
        inline const std::vector<Line*>& getLines () const;
    public:
        void  add    ( Node* );
        void  add ( Line* line );
        bool  remove ( Node* );
        bool  remove ( Line* line );
        void toXml( std::ostream& ) const;
        static Net* fromXml ( Cell* cell, xmlTextReaderPtr reader );
  };

  inline const std::vector<Line*>& Net::getLines () const
  { return lines_; }
}

#endif
