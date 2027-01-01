#include "CellViewer.h"
#include "CellWidget.h"
#include "CellsLib.h"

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
  cellWidget_ = new CellWidget();
  saveCellDialog_ = new SaveCellDialog();
  OpenCellDialog_ = new OpenCellDialog();
  instancesWidget_ = new InstancesWidget();
  cellsLib_ = new CellsLib(this);

  // setCentralWidget(cellWidget_);
  setCentralWidget(cellsLib_);

  // Créer le menu au dessus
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
}

CellViewer::~CellViewer() {
  delete cellWidget_;
  delete saveCellDialog_;
}

Cell *CellViewer::getCell() const { return cell_; }
void CellViewer::setCell(Cell *cell) { cell_ = cell; }
void CellViewer::saveCell() {
  std::cout << "bouton save clické\n";
  QString msg = QString("Veuillez entrer un nom");
  saveCellDialog_->run(msg);

  // Recup la cell
  Cell *cell = getCell();
  if (cell == nullptr)
    return;

  // SAve la cell
  string name = "./cells/" + msg.toStdString() + ".xml";
  ofstream file(name);
  cell->toXml(file);
}

void CellViewer::openCell() { // TODO
  std::cout << "bouton open clické\n";
  QString msg = QString("Veuillez entrer un nom");
  OpenCellDialog_->run(msg);
  string name = msg.toStdString();

  // Cherche si en mémoire
  Cell *cell = Cell::find(name);

  // Load la cell
  if (cell == NULL)
    cell = Cell::load(name);

  // Ajout en focus
  if (cell != NULL)
    setCell(cell);
}

void CellViewer::showInstancesWidget(){
    std::cout << "bouton widget clické\n";
}
