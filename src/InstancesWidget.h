#ifndef NETLIST_INSTANCES_WIDGET_H
#define NETLIST_INSTANCES_WIDGET_H

#include <QWidget>
#include <QTableView>
#include <QPushButton>

#include "InstancesModel.h"

namespace Netlist{
  class Cell;
}

class CellViewer;

class InstancesWidget : public QWidget {
    Q_OBJECT;
  public:
                  InstancesWidget ( QWidget* parent=NULL );
            void  setCellViewer   ( CellViewer* );
            int   getSelectedRow  () const;
    inline  void  setCell         ( Netlist::Cell* );
  public slots:
            void  load            ();
  private:
            CellViewer*     cellViewer_;
            InstancesModel* baseModel_;
            QTableView*     view_;
            QPushButton*    load_;
};

inline  void InstancesWidget::setCell         ( Netlist::Cell* cell) {
  baseModel_->setCell(cell);
}

#endif
