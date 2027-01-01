#include <QLineEdit>
#include <QDialog>

class OpenCellDialog : public QDialog {
    Q_OBJECT ;
public :
    OpenCellDialog ( QWidget * parent = NULL );
    bool run ( QString & name );
    const QString getCellName () const ;
    void setCellName ( const QString & );
protected :
    QLineEdit * lineEdit_ ;
};
