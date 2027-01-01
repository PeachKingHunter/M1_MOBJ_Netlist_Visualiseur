# -*- explicit-buffer-name: "CMakeLists.txt<M1-MOBJ/4-5>" -*-
#
# To display executed commands, use:
#     > cmake -DCMAKE_VERBOSE_MAKEFILE:STRING=YES ../src

 cmake_minimum_required(VERSION 2.8.0)
 project(SCHEMATIC)

# detection de Qt4.
find_package(Qt4     REQUIRED)

# Chargement des macros additionnelles de Qt.
include(${QT_USE_FILE})

# Detection de LibXml2.
find_package(LibXml2)

# Trouver les includes de LibXml2.
include_directories( ${SCHEMATIC_SOURCE_DIR} ${LIBXML2_INCLUDE_DIR} )

set (CMAKE_CXX_FLAGS            "-Wall -g" CACHE STRING "C++ Compiler Release options." FORCE)
set (CMAKE_INSTALL_PREFIX       "../install" )


include_directories( ${SCHEMATIC_SOURCE_DIR}
  ${LIBXML2_INCLUDE_DIR}
)

set( includes     Indentation.h
  Term.h
  Net.h
  Instance.h
  Point.h
  Node.h
  Cell.h
  XmlUtil.h
  Line.h
  Symbol.h
  Box.h
  shape/Shape.h
  shape/BoxShape.h
  shape/ElipseShape.h
  shape/ArcShape.h
  shape/LineShape.h
  shape/TermShape.h
)

set( cpps         Indentation.cpp
  Term.cpp
  Net.cpp
  Instance.cpp
  Point.cpp
  Node.cpp
  Cell.cpp
  Main.cpp
  XmlUtil.cpp
  Line.cpp
  Symbol.cpp
  Box.cpp
  shape/Shape.cpp
  shape/BoxShape.cpp
  shape/ElipseShape.cpp
  shape/ArcShape.cpp
  shape/LineShape.cpp
  shape/TermShape.cpp
)

# Liste des fichiers include contenant des classes dérivées de QWidget.
# L'ensemble des fichiers include du projet se trouve ainsi divisé en
# deux, suivant qu'ils contiennent ou non des QWidgets.
set( mocIncludes  SaveCellDialog.h
                  CellWidget.h
                  CellViewer.h
   )

# Appel au Meta-object Compiler de Qt, pour les mocIncludes.
# Construit la liste des .cpp additionnels "mocCpps".
qt4_wrap_cpp( mocCpps  ${modIncludes} )

# L'exécutable est construit avec les .cpp ordinaires ET les
# .cpp générés par MOC.
add_executable( tme810  ${cpps} ${mocCpps} )

# Ajout des bibliothèques Qt (il y en a plusieurs) pour l'édition de liens.
target_link_libraries( tme810  ${QT_LIBRARIES} ${LIBXML2_LIBRARIES} )

# On installe *tous* les includes (non-Qt & Qt).
install ( TARGETS      tme810        DESTINATION bin )
install( FILES  ${includes} ${mocIncludes}  DESTINATION include )
