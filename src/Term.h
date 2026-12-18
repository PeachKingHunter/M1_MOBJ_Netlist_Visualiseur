#pragma once

#include <string>
#include <ostream>
#include "Node.h"


namespace Netlist {

    class Cell;
    class Instance;
    class Net;

class Term {
public:
	enum Type      { Internal=1, External=2 };
	enum Direction { In=1, Out=2, Inout=3, Tristate=4, Transcv=5, Unknown=6 };
private:
	void*         owner_; // Instance ou Cell
	std::string   name_;
	Direction     direction_;
	Type          type_; // Internal -> Instance
	Net*          net_; // External Cell
	NodeTerm          node_; // Un objet complet Node
public:
		 Term ( Cell*    , const std::string& name, Direction );
		 Term ( Instance*, const Term* modelTerm );
		~Term ();
public:
	static std::string  toString    ( Type );
	static std::string  toString    ( Direction );
	static Direction    toDirection ( std::string );
	inline bool               isInternal   () const;
	inline bool               isExternal   () const;
	inline const std::string& getName      () const;
	inline Node*              getNode      ();
	inline Net*               getNet       () const;
	inline Cell*              getCell      () const;
	       Cell*              getOwnerCell () const;
	inline Instance*          getInstance  () const;
	inline Direction          getDirection () const;
	inline Point              getPosition  () const;
	inline Type               getType      () const;

  static Type  toType       (std::string);
         void  setNet       ( Net* );
         void  setNet       ( const std::string& );
  inline void  setDirection ( Direction );
         void  setPosition  ( const Point& );
         void  setPosition  ( int x, int y );
         void toXml ( std::ostream& stream );
  static Term* fromXml ( Cell* cell, xmlTextReaderPtr reader );
};

inline Cell * Term::getCell() const {
	return (isExternal() ? static_cast<Cell *>(owner_) : nullptr);
}

inline Instance *Term::getInstance() const {
	return (isInternal() ? static_cast<Instance *>(owner_) : nullptr);
}

inline bool               Term::isInternal   () const{return type_ == Type::Internal;}
inline bool               Term::isExternal   () const{return type_ == Type::External;}
inline const std::string& Term::getName      () const{return name_;}
inline Node*              Term::getNode      () {return &node_;}
inline Net*               Term::getNet       () const{return net_;}

inline Term::Direction    Term::getDirection () const{return direction_;}
inline Point              Term::getPosition  () const{return node_.getPosition();}
inline Term::Type         Term::getType      () const {return type_;}
inline void               Term::setDirection (Term::Direction dir) {direction_ = dir;}
//inline Cell*              Term::getCell      () const{return isExternal() ? owner_ : nullptr;}
//inline Instance*          Term::getInstance  () const{return isInternal() ? owner_ : nullptr;}
}
