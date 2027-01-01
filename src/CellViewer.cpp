#include "CellViewer.h"
#include "CellWidget.h"

#include <QWidget>
#include <cstdio>
#include <iostream>
#include <qmainwindow.h>

#include <QAction>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>

CellViewer::CellViewer(QWidget *parent)
    : QMainWindow(parent), cellWidget_(NULL), saveCellDialog_(NULL)
{
  cellWidget_ = new CellWidget();
  saveCellDialog_ = new SaveCellDialog();
  OpenCellDialog_ = new OpenCellDialog();
  setCentralWidget(cellWidget_);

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

CellViewer::~CellViewer() {}                          // TODO
Cell *CellViewer::getCell() const { return nullptr; } // TODO
void CellViewer::setCell(Cell *) {}                   // TODO
                                                      //
void CellViewer::saveCell() {                         // TODO
  std::cout << "bouton save clické\n";
  QString msg = QString("Veuillez entrer un nom");
  saveCellDialog_->run(msg);

}

void CellViewer::openCell() { // TODO
  std::cout << "bouton load clické\n";
  QString msg = QString("Veuillez entrer un nom");
  OpenCellDialog_->run(msg);
}
