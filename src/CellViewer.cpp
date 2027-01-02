#include "CellViewer.h"
#include "CellWidget.h"
#include "CellsLib.h"
#include "CellsModel.h"

#include <QWidget>
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>

#include <qmainwindow.h>

#include <QAction>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <string>

using namespace std;

CellViewer::CellViewer(QWidget *parent)
    : QMainWindow(parent), cellWidget_(NULL), saveCellDialog_(NULL) {

  // Les Variables
  cellWidget_ = new CellWidget();
  saveCellDialog_ = new SaveCellDialog();
  OpenCellDialog_ = new OpenCellDialog();

  instancesWidget_ = new InstancesWidget();
  instancesWidget_->setCellViewer(this);

  cellsLib_ = new CellsLib();
  cellsLib_->setCellViewer(this);

  setCentralWidget(cellWidget_);
  // setCentralWidget(cellsLib_);
  // setCentralWidget(instancesWidget_);

  // Créer le menu au dessus avec file
  QMenu *fileMenu = menuBar()->addMenu("&File");

  // Ajout de ouvrir cell
  QAction *action = new QAction("Open cell", this);
  action->setShortcut(QKeySequence("Ctrl+O"));
  action->setVisible(true);
  fileMenu->addAction(action);
  connect(action, SIGNAL(triggered()), this, SLOT(openCell()));

  // Ajout de l'option Save as
  action = new QAction("&Save As", this);
  // action->setStatusTip("Save to disk (rename) the Cell");
  action->setShortcut(QKeySequence("Ctrl+S"));
  action->setVisible(true);
  fileMenu->addAction(action);
  connect(action, SIGNAL(triggered()), this, SLOT(saveCell()));

  // Ajout de l'option Quit
  action = new QAction("&Quit", this);
  // action->setStatusTip("Exit the Netlist Viewer");
  action->setShortcut(QKeySequence("Ctrl+Q"));
  action->setVisible(true);
  fileMenu->addAction(action);
  connect(action, SIGNAL(triggered()), this, SLOT(close()));

  // Ajout de window dans le menu au dessus
  QMenu *windowMenu = menuBar()->addMenu("&Window");

  action = new QAction("Cells in memory", this);
  action->setShortcut(QKeySequence("Ctrl+C"));
  action->setVisible(true);
  windowMenu->addAction(action);
  connect(action, SIGNAL(triggered()), this, SLOT(showCellsLib()));

  action = new QAction("Instances in current cell", this);
  action->setShortcut(QKeySequence("Ctrl+I"));
  action->setVisible(true);
  windowMenu->addAction(action);
  connect(action, SIGNAL(triggered()), this, SLOT(showInstancesWidget()));
}

CellViewer::~CellViewer() {
  delete cellWidget_;
  delete saveCellDialog_;
}

Cell *CellViewer::getCell() const { return cell_; }
void CellViewer::setCell(Cell *cell) {
  cell_ = cell;
  cellWidget_->setCell(cell);
  instancesWidget_->setCell(cell);
}

// Fonctions appelé sur l'appuie d'un bouton
void CellViewer::saveCell() {
  std::cout << "-> Button appuyé: Save Cell\n";

  QString msg = QString("Veuillez entrer un nom");
  int res = saveCellDialog_->run(msg);
  if (res == 0) {
    std::cout << "Cancelled" << std::endl;
    return;
  }

  // Recup la cell
  std::cout << "Récupère la cell en mémoire" << std::endl;
  Cell *cell = getCell();
  if (cell == nullptr)
    return;

  // SAve la cell
  string name = "./cells/" + msg.toStdString() + ".xml";
  ofstream file(name);
  cell->toXml(file);
  std::cout << "Cell sauvegarder sous le chemin: \"" << name << "\""
            << std::endl
            << std::endl;
}

void CellViewer::openCell() {
  std::cout << "-> Button appuyé: Open Cell\n";

  QString msg = QString("Veuillez entrer un nom");
  int res = OpenCellDialog_->run(msg);
  if (res == 0) {
    std::cout << "Cancelled" << std::endl;
    return;
  }
  string name = msg.toStdString();

  // Cherche si en mémoire
  std::cout << "Recherche de la cell" << std::endl;
  Cell *cell = Cell::find(name);

  // Load la cell si pas en mémoire
  if (cell == NULL)
    cell = Cell::load(name);

  // Ajout en focus
  if (cell != NULL) {
    setCell(cell);
    cellsLib_->getBaseModel()->refresh();
    std::cout << "Cell charger et focus" << std::endl;
    std::cout << "Son nom: " << cell->getName() << std::endl << std::endl;
  }
}

void CellViewer::showInstancesWidget() {
  std::cout << "-> Show Widget" << std::endl << std::endl;
  instancesWidget_->show();
}

void CellViewer::showCellsLib() {
  std::cout << "-> Show CellsLib" << std::endl << std::endl;
  cellsLib_->show();

}

